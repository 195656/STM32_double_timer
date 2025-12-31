# include "KEY.h"
# include "stm32f1xx_hal_gpio.h"

extern uint16_t key_count;
uint8_t Key_GetNum(void)
{
	uint8_t KeyNum = 0;
	if(HAL_GPIO_ReadPin(GPIOB,GPIO_PIN_10)==0)
	{
		HAL_Delay(20);
		if(HAL_GPIO_ReadPin(GPIOB, GPIO_PIN_10) == 0)
		{
		while(HAL_GPIO_ReadPin(GPIOB,GPIO_PIN_10)==0);
		KeyNum=1;
		key_count++;
			HAL_Delay(20);
		}
	}
	
	return KeyNum;
	
}
