// multimod_i2c.c
// Date Created: 2023-07-25
// Date Updated: 2023-07-27
// Defines for I2C functions

/************************************Includes***************************************/

#include "../multimod_i2c.h"

#include <stdio.h>
#include <stddef.h>

#include <driverlib/gpio.h>
#include <driverlib/sysctl.h>
#include <driverlib/pin_map.h>

#include <inc/tm4c123gh6pm.h>
#include <inc/hw_i2c.h>

/************************************Includes***************************************/

/********************************Public Functions***********************************/

// I2C_Init
// Initializes specified I2C module
// Param uint32_t "mod": base address of module
// Return: void
void I2C_Init(uint32_t mod) {
    // which I2C module?
    if(mod == I2C_A_BASE){
        // Enables
        SysCtlPeripheralEnable(SYSCTL_PERIPH_GPIOA);
        SysCtlPeripheralEnable(SYSCTL_PERIPH_I2C1);

        // Which signal should PA6/7 be connected to
        GPIOPinConfigure(GPIO_PA6_I2C1SCL);
        GPIOPinConfigure(GPIO_PA7_I2C1SDA);

        // How do PA6/7 behave
        GPIOPinTypeI2CSCL(GPIO_PORTA_BASE, GPIO_PIN_6);
        GPIOPinTypeI2C(GPIO_PORTA_BASE, GPIO_PIN_7);

        // Configure as master
        I2CMasterInitExpClk(I2C_A_BASE, SysCtlClockGet(), false);
    }
    else if(mod == I2C_B_BASE){ // B and C are equivalent
        // Enables
        SysCtlPeripheralEnable(SYSCTL_PERIPH_GPIOB);
        SysCtlPeripheralEnable(SYSCTL_PERIPH_I2C0);

        // Which signal should PA6/7 be connected to
        GPIOPinConfigure(GPIO_PB2_I2C0SCL);
        GPIOPinConfigure(GPIO_PB3_I2C0SDA);

        // How do PA6/7 behave
        GPIOPinTypeI2CSCL(GPIO_PORTB_BASE, GPIO_PIN_2);
        GPIOPinTypeI2C(GPIO_PORTB_BASE, GPIO_PIN_3);

        // Configure as master
        I2CMasterInitExpClk(I2C_B_BASE, SysCtlClockGet(), false);
    }

}

// I2C_WriteSingle
// Writes a single byte to an address.
// Param uint32_t "mod": base address of module
// Param uint8_t "addr": address to device
// Param uint8_t "byte": byte to send
// Return: void
void I2C_WriteSingle(uint32_t mod, uint8_t addr, uint8_t byte) {
    // Configure I2C module mod to write (false) to addr
    I2CMasterSlaveAddrSet(mod, addr, false);

    // Load a byte to be transmitted from master to slave (put into the register)
    I2CMasterDataPut(mod, byte);

    // Transmit (single send)
    I2CMasterControl(mod, I2C_MASTER_CMD_SINGLE_SEND);

    // Wait for transmission to be done
    while(I2CMasterBusy(mod));

    return;
}

// I2C_ReadSingle
// Reads a single byte from address.
// Param uint32_t "mod": base address of module
// Param uint8_t "addr": address to device
// Return: uint8_t
uint8_t I2C_ReadSingle(uint32_t mod, uint8_t addr) {
    // Configure I2C module mod to read (true) from addr i.e. which slave device do I want to read from?
    I2CMasterSlaveAddrSet(mod, addr, true);

    // Perform a read transaction (single send)
    I2CMasterControl(mod, I2C_MASTER_CMD_SINGLE_RECEIVE);

    // Wait for transmission to be done
    while(I2CMasterBusy(mod));

    // Read from address, store it in data (read from register)
    uint32_t data = I2CMasterDataGet(mod);

    // Return data
    return data;
 }

// I2C_WriteMultiple
// Write multiple bytes to a device.
// Param uint32_t "mod": base address of module
// Param uint8_t "addr": address to device
// Param uint8_t* "data": pointer to an array of bytes
// Param uint8_t "num_bytes": number of bytes to transmit
// Return: void
void I2C_WriteMultiple(uint32_t mod, uint8_t addr, uint8_t* data, uint8_t num_bytes) {
    // Make sure this is actually multiple bytes
    if(num_bytes < 2){
        printf("Num_bytes is less than 2");
        return;
    }

    // Configure I2C module mod to write (false) to addr
    I2CMasterSlaveAddrSet(mod, addr, false);

    // Counter to keep track of bytes
    size_t counter = 0;

    // Load the first byte to be transmitted from master to slave (put into the register)
    I2CMasterDataPut(mod, data[counter]);

    // Transmit (start)
    I2CMasterControl(mod, I2C_MASTER_CMD_BURST_SEND_START);

    // Wait for transmission to be done
    while(I2CMasterBusy(mod));

    // Increment byte
    counter++;

    // Intermediate bytes
    size_t i;
    for(i = 0; i < num_bytes - 2; i++){
        I2CMasterDataPut(mod, data[counter]); // Load int. byte to register
        I2CMasterControl(mod, I2C_MASTER_CMD_BURST_SEND_CONT); // Continue
        while(I2CMasterBusy(mod)); // Wait for transmission to complete
        counter++;
    }

    // Load the final byte to be transmitted from master to slave (put into the register)
    I2CMasterDataPut(mod, data[num_bytes - 1]);

    // Transmit (final)
    I2CMasterControl(mod, I2C_MASTER_CMD_BURST_SEND_FINISH);

    // Wait for transmission to be done
    while(I2CMasterBusy(mod));

    return;
}

// I2C_ReadMultiple
// Read multiple bytes from a device.
// Param uint32_t "mod": base address of module
// Param uint8_t "addr": address to device
// Param uint8_t* "data": pointer to an array of bytes
// Param uint8_t "num_bytes": number of bytes to read
// Return: void
void I2C_ReadMultiple(uint32_t mod, uint8_t addr, uint8_t* data, uint8_t num_bytes) {
    // Make sure this is actually multiple bytes
    if(num_bytes < 2){
        printf("Num_bytes is less than 2");
        return;
    }

    // Configure I2C module mod to read (true) to addr
    I2CMasterSlaveAddrSet(mod, addr, true);

    // Counter to keep track of bytes
    size_t counter = 0;

    // Perform a read transaction (first byte)
    I2CMasterControl(mod, I2C_MASTER_CMD_BURST_RECEIVE_START);

    // Wait for transmission to be done
    while(I2CMasterBusy(mod));

    // Read from address, store it in data (read from register)
    data[counter] = I2CMasterDataGet(mod);

    // Increment counter
    counter++;

    // Handle intermediate bytes
    size_t i;
    for(i = 0; i < num_bytes - 2; i++){
        I2CMasterControl(mod, I2C_MASTER_CMD_BURST_RECEIVE_CONT); // read transaction
        while(I2CMasterBusy(mod)); // Wait for transmission to be done
        data[counter] = I2CMasterDataGet(mod);
        counter++;
    }

    // Perform a read transaction (final byte)
    I2CMasterControl(mod, I2C_MASTER_CMD_BURST_RECEIVE_FINISH);

    // Wait for transmission to be done
    while(I2CMasterBusy(mod));

    // Read from address, store it in data (read from register)
    data[counter] = I2CMasterDataGet(mod);

    return;
}

/********************************Public Functions***********************************/

