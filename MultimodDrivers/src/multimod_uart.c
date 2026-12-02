// multimod_uart.c
// Date Created: 2023-07-25
// Date Updated: 2023-07-27
// Defines for UART functions

/************************************Includes***************************************/

#include "../multimod_uart.h"

#include <stdint.h>
#include <stdbool.h>

#include <inc/tm4c123gh6pm.h>
#include <inc/hw_memmap.h>
#include <inc/hw_gpio.h>

#include <uartstdio.h>
#include <driverlib/gpio.h>
#include <driverlib/uart.h>
#include <driverlib/sysctl.h>
#include <driverlib/pin_map.h>

/************************************Includes***************************************/

/********************************Public Functions***********************************/

// UART_Init
// Initializes UART serial communication with PC
// Return: void
void UART_Init() {
    // Enable port A
    SysCtlPeripheralEnable(SYSCTL_PERIPH_GPIOA);

    // Enable UART0 module
    SysCtlPeripheralEnable(SYSCTL_PERIPH_UART0);

    // Configure UART0 pins on port A
    GPIOPinConfigure(GPIO_PA0_U0RX);
    GPIOPinConfigure(GPIO_PA1_U0TX);
    GPIOPinTypeUART(GPIO_PORTA_BASE, 0x3);

    // Set UART clock source
    UARTClockSourceSet(UART0_BASE, UART_CLOCK_SYSTEM);

    // Configure UART baud rate
    UARTStdioConfig(0, 115200, SysCtlClockGet());
}

void UART_BeagleBone_Init(){
    // Enable port C
    SysCtlPeripheralEnable(SYSCTL_PERIPH_GPIOC);

    // Enable UART4 module
    SysCtlPeripheralEnable(SYSCTL_PERIPH_UART4);

    // Beagle is connected to PC4/5
    GPIOPinConfigure(GPIO_PC4_U4RX);
    GPIOPinConfigure(GPIO_PC5_U4TX);
    GPIOPinTypeUART(GPIO_PORTC_BASE, 0b00110000);

    // Set UART clock source
    UARTClockSourceSet(UART4_BASE, UART_CLOCK_SYSTEM);

    // Configure UART baud rate
    UARTConfigSetExpClk(
        UART4_BASE,
        SysCtlClockGet(),
        115200,
        UART_CONFIG_STOP_ONE | UART_CONFIG_PAR_NONE | UART_CONFIG_WLEN_8
    );


}


/********************************Public Functions***********************************/

