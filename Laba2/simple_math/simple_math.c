#include "simple_math.h"


int add(int a, int b){
return a + b;
};//
//<>
int sub(int a, int b){
return a - b;
};//
//<>
int mul(int a, int b){
return a * b;
};//
//<>
int div(int a, int b){
return a / b;
};//
//<>
uint16_t LedBlinking(GPIO_TypeDef* GPIOx, uint16_t GPIO_Pin, int* countLedBlinkingPeriod, int const countLedBlinking, int* numberSwitches){
	(*countLedBlinkingPeriod)--;
	if(*countLedBlinkingPeriod == 0){
		(*numberSwitches)--;
		HAL_GPIO_TogglePin(GPIOx, GPIO_Pin);
		*countLedBlinkingPeriod = countLedBlinking;

	};
	if(*numberSwitches == 0){
		return 1;
	}else{
		return 0;
	}
};//
//<>
