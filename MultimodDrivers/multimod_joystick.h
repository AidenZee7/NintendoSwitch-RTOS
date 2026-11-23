#ifndef MULTIMOD_JOYSTICK_H
#define MULTIMOD_JOYSTICK_H

#include <stdint.h>

void JOYSTICK_Init(void);

void JOYSTICK_IntEnable(void);

uint32_t JOYSTICK_GetXY(void);

#endif
