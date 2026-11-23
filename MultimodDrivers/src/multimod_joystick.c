#include "../multimod_joystick.h"
#include <stdint.h>
#include <stdbool.h>
#include <inc/hw_gpio.h>
#include <inc/hw_memmap.h>
#include <inc/hw_ints.h>


#include <driverlib/gpio.h>
#include <driverlib/sysctl.h>
#include <driverlib/pin_map.h>
#include <driverlib/adc.h>
#include <driverlib/interrupt.h>

#include <inc/hw_i2c.h>


void JOYSTICK_Init(){
    // Enable peripherals
    SysCtlPeripheralEnable(SYSCTL_PERIPH_ADC1);
    SysCtlPeripheralEnable(SYSCTL_PERIPH_GPIOE);
    SysCtlPeripheralEnable(SYSCTL_PERIPH_GPIOD);

    // Wait for them to be ready
    while(!SysCtlPeripheralReady(SYSCTL_PERIPH_ADC1));
    while(!SysCtlPeripheralReady(SYSCTL_PERIPH_GPIOE));
    while(!SysCtlPeripheralReady(SYSCTL_PERIPH_GPIOD));

    // Declare Pin Types
    GPIOPinTypeADC(GPIO_PORTE_BASE, GPIO_PIN_3 | GPIO_PIN_2); // (JOY_X, JOY_Y) must be analog
    GPIOPinTypeGPIOInput(GPIO_PORTD_BASE, GPIO_PIN_2); // (JOY_S) push button, must be digital

    // Set up sequence
    ADCSequenceConfigure(ADC1_BASE, 0, ADC_TRIGGER_PROCESSOR, 1); // Configure sample sequencer 0 to convert when processor triggers

    ADCSequenceStepConfigure(ADC1_BASE, 0, 0, ADC_CTL_CH0); // ADC CH 0 = Joy_X
    ADCSequenceStepConfigure(ADC1_BASE, 0, 1, ADC_CTL_CH1 | ADC_CTL_END | ADC_CTL_IE); // ADC CH 1 = Joy_Y, mark as end, generate interrupt

    ADCSequenceEnable(ADC1_BASE, 0); // Enable sequencer 0

}

void JOYSTICK_IntEnable(){
    GPIOIntTypeSet(GPIO_PORTD_BASE, GPIO_PIN_2, GPIO_FALLING_EDGE);
    GPIOIntEnable(GPIO_PORTD_BASE, GPIO_PIN_2); // enables PD2 interrupt, press joystick
    IntEnable(INT_GPIOD);
}

uint32_t JOYSTICK_GetXY(void){
    ADCProcessorTrigger(ADC1_BASE, 0); // Triggers ADC Sequence
    while(ADCBusy(ADC1_BASE)); // Wait for conversion to complete
    uint32_t data[2];
    ADCSequenceDataGet(ADC1_BASE, 0, data);
    return (data[1] << 16 | data[0]);
}
