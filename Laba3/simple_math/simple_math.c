#include "simple_math.h"

void LedBlinking(GPIO_TypeDef* GPIOx, uint16_t GPIO_Pin, int16_t* LEDStateSwitchingCounter, int16_t const settingSwitchingTime){
	(*LEDStateSwitchingCounter)--;
	if(*LEDStateSwitchingCounter == 0){
		HAL_GPIO_TogglePin(GPIOx, GPIO_Pin);
		*LEDStateSwitchingCounter = settingSwitchingTime;
	};
};//
//<>
void executeTriger(GPIO_PinState PinState, uint16_t* outTrigger){
	static GPIO_PinState lastPinState = GPIO_PIN_RESET;
	if ((PinState == GPIO_PIN_SET) && (lastPinState == GPIO_PIN_RESET)) {
		*outTrigger = 1;
	}else{
		*outTrigger = 0;
	}// if end
	lastPinState = PinState;
};//
//<>
