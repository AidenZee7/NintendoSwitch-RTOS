// multimod_BMI160.c
// Date Created: 2023-07-25
// Date Updated: 2023-07-27
// Defines for BMI160 functions

/************************************Includes***************************************/

#include "../multimod_BMI160.h"

#include <stdint.h>
#include "../multimod_i2c.h"

/************************************Includes***************************************/

/********************************Public Functions***********************************/

// BMI160_Init
// Initializes the BMI160. Currently enables the accelerometer
// in full-power mode.
// Return: void
void BMI160_Init() {
    I2C_Init(I2C_A_BASE); // BMI is permanently tied to I2C module A
    
    // Software Reset
    BMI160_WriteRegister(0x7E, 0xB6);

    SysCtlDelay(SysCtlClockGet() / 300); // wait

    // PMU register is 0x7E, register needs to = 0x11, powers on
    BMI160_WriteRegister(0x7E, 0x11); // accel
    SysCtlDelay(SysCtlClockGet() / 300); // wait

    BMI160_WriteRegister(0x7E, 0x15); // gyroscope
    SysCtlDelay(SysCtlClockGet() / 300); // wait

    BMI160_WriteRegister(0x7E, 0x19); // magnetometer
    SysCtlDelay(SysCtlClockGet() / 300); // wait
    return;
}

// BMI160_WriteRegister
// Writes to a register address in the BMI160.
// Param uint8_t "addr": Register address
// Param uint8_t "data": data to write
// Return: void
void BMI160_WriteRegister(uint8_t addr, uint8_t data) {
    // Protocol = <Slave Addr + R/W> | <Reg Addr> | <Data>
    // Slave Address (0x69) + Read bit

    // <Reg Addr> | <Data>
    uint8_t controldata[2] = {addr, data};

    // Write
    I2C_WriteMultiple(I2C_A_BASE, 0x69, controldata, 2);
}

// BMI160_ReadRegister
// Reads from a register address in the BMI160.
// Param uint8_t "addr": Register address
// Return: void
uint8_t BMI160_ReadRegister(uint8_t addr) {
    // Protocol = <Slave Addr + R/W> | <Reg Addr> => <Data>
    // Slave Address (0x69) + Read bit & <Reg Addr>
    I2C_WriteSingle(I2C_A_BASE, 0x69, addr);

    // return the data
    return I2C_ReadSingle(I2C_A_BASE, 0x69);
}

// BMI160_MultiReadRegister
// Uses the BMI160 auto-increment function to read from multiple registers.
// Param uint8_t "addr": beginning register address
// Param uint8_t* "data": pointer to an array to store data in
// Param uint8_t "num_bytes": number of bytes to read
// Return: void
void BMI160_MultiReadRegister(uint8_t addr, uint8_t* data, uint8_t num_bytes) {
    // Protocol = <Slave Addr + R/W> | <Reg Addr> => <Data>
    // Slave Address (0x69) + Read bit & <Reg Addr>
    I2C_WriteSingle(I2C_A_BASE, 0x69, addr);

    // Multi read
    I2C_ReadMultiple(I2C_A_BASE, 0x69, data, num_bytes);

    return;
}

// BMI160_AccelXGetResult
// Gets the 16-bit x-axis acceleration result.
// Return: uint16_t
int16_t BMI160_AccelXGetResult() {
    // if not read, wait till read

        // your code here

    // read data

        // your code here

    // write data 

        // your code here

    return (0);
}

// BMI160_AccelYGetResult
// Gets the 16-bit y-axis acceleration result.
// Return: uint16_t
int16_t BMI160_AccelYGetResult() {
    // same as last

    return (0);
}

// BMI160_AccelZGetResult
// Gets the 16-bit z-axis acceleration result.
// Return: uint16_t
int16_t BMI160_AccelZGetResult() {
    return (0);
}

// BMI160_GyroXGetResult
// Gets the 16-bit x-axis gyroscope result.
// Return: uint16_t
int16_t BMI160_GyroXGetResult() {
    // if not read, wait till read
        // your code here

    // read data
        // your code here

    // write data 
        // your code here

    return (0);
}

// BMI160_GyroYGetResult
// Gets the 16-bit y-axis gyroscope result.
// Return: uint16_t
int16_t BMI160_GyroYGetResult() {
    // if not read, wait till read
        // your code here

    // read data
        // your code here

    // write data 
        // your code here

    return (0);
}

// BMI160_GyroZGetResult
// Gets the 16-bit z-axis gyroscope result.
// Return: uint16_t
int16_t BMI160_GyroZGetResult() {
    // if not read, wait till read
        // your code here

    // read data
        // your code here

    // write data 
        // your code here

    return 0;
}

// BMI160_AccelXYZGetResult
// Stores the 16-bit XYZ accelerometer results in an array.
// Param uint16_t* "data": pointer to an array of 16-bit data.
// Return: void
void BMI160_AccelXYZGetResult(uint16_t* data) {
    // if not read, wait till read
        // your code here

    // read data
        // your code here

    // write data 
        // your code here

    return;
}

// BMI160_GyroXYZGetResult
// Stores the 16-bit XYZ gyroscope results in an array.
// Param uint16_t* "data": pointer to an array of 16-bit data.
// Return: void
void BMI160_GyroXYZGetResult(uint16_t* data) {
    // if not read, wait till read
        // your code here

    // read data
        // your code here

    // write data 
        // your code here

    return;
}

// BMI160_GetDataStatus
// Gets the status register to determine if data is ready to read.
// Return: uint8_t
uint8_t BMI160_GetDataStatus() {
    // insert your code here
    return 0;

}


/********************************Public Functions***********************************/
