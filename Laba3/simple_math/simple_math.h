// simple_math.h
#include "main.h"
#include "stm32f4xx_hal_gpio.h"
#include "stm32f407xx.h"
#ifndef SIMPLE_MATH
#define SIMPLE_MATH


void LedBlinking(GPIO_TypeDef* GPIOx, uint16_t GPIO_Pin, int16_t* LEDStateSwitchingCounter, int16_t const settingSwitchingTime);
void executeTriger(GPIO_PinState PinState, uint16_t* outTriger);

#endif
