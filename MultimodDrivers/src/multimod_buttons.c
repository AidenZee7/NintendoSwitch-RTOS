#include "../multimod_buttons.h"
#include "../multimod_i2c.h"
#include <driverlib/sysctl.h>
#include <driverlib/gpio.h>

#define SLAVE_ADDR 0x23 // Slave Address: 0x22

void MultimodButtons_Init(void){
    I2C_Init(I2C_A_BASE);
    // Command = 6, 7 
    // Slave Address + R/W | Command | Data0 | Data1 data[2] = {6, 0x1E};
    uint8_t data[2] = {6, 0x1E}; // CMD: 6, data -> 1 = input, 0 = output 
    I2C_WriteMultiple(I2C_A_BASE, SLAVE_ADDR, data, 2);

    // Interrupts
    SysCtlPeripheralEnable(SYSCTL_PERIPH_GPIOE);
    GPIOPinTypeGPIOInput(GPIO_PORTE_BASE, GPIO_PIN_4); // found on PE4
    GPIOIntTypeSet(GPIO_PORTE_BASE, GPIO_PIN_4, GPIO_FALLING_EDGE);
    GPIOIntEnable(GPIO_PORTE_BASE, GPIO_PIN_4);
}


uint16_t MultimodButtons_Get(void){
    I2C_WriteSingle(I2C_A_BASE, SLAVE_ADDR, 0x0); // CMD = 0x0 gives input port 0
    uint8_t data0 = I2C_ReadSingle(I2C_A_BASE, SLAVE_ADDR);

    I2C_WriteSingle(I2C_A_BASE, SLAVE_ADDR, 0x1); // CMD = 0x1 gives input port 1
    uint8_t data1 = I2C_ReadSingle(I2C_A_BASE, SLAVE_ADDR);

    uint16_t combined = (uint16_t)(data1 << 8 | data0);
    return combined;
}
