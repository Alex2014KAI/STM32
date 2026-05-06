// simple_math.h
#include "main.h"
#include "stm32f4xx_hal_gpio.h"
#include "stm32f407xx.h"


#ifndef SIMPLE_MATH
#define SIMPLE_MATH

int add(int a, int b);
//
int sub(int a, int b);
//
int mul(int a, int b);
//
int div(int a, int b);
//
uint16_t LedBlinking(GPIO_TypeDef* GPIOx, uint16_t GPIO_Pin, int* countLedBlinkingPeriod, int const countLedBlinking, int* numberSwitches);

#endif
