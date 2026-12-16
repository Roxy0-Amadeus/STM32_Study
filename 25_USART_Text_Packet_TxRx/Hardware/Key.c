#include "stm32f10x.h"                  // Device header

typedef enum
{
	KEY_RELEASED = 0,
	KEY_PRESS_FILTER,
	KEY_PRESSED,
	KEY_RELEASE_FILTER
	
}KeyState_t;

static KeyState_t Key_State = KEY_RELEASED;
static uint8_t Key_Count = 0;

void Key_Init(void)
{
	RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOB, ENABLE);
	
	GPIO_InitTypeDef GPIO_InitStructure;
	GPIO_InitStructure.GPIO_Mode = GPIO_Mode_IPU;
	GPIO_InitStructure.GPIO_Pin = GPIO_Pin_12;
	GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
	GPIO_Init(GPIOB, &GPIO_InitStructure);
}

uint8_t Key_Scan(void)
{
	uint8_t Pressed;
	
	Pressed = (GPIO_ReadInputDataBit(GPIOB, GPIO_Pin_12) == Bit_RESET);
	
	switch(Key_State)
	{
		case KEY_RELEASED:
			if(Pressed)
			{
				Key_State = KEY_PRESS_FILTER;
				Key_Count = 0;
			}
		break;
			
		case KEY_PRESS_FILTER:
			if(Pressed)
			{
				Key_Count++;
				if(Key_Count >= 20)
				{
					Key_State = KEY_PRESSED;
					Key_Count = 0;
					
					return 1;
				}
			}
			else
			{
				Key_State = KEY_RELEASED;
				Key_Count = 0;
			}
		break;
			
		case KEY_PRESSED:
			if(!Pressed)
			{
				Key_State = KEY_RELEASE_FILTER;
				Key_Count = 0;
			}
		break;
			
		case KEY_RELEASE_FILTER:
			if(!Pressed)
			{
				Key_Count++;
				if(Key_Count >= 20)
				{
					Key_State = KEY_RELEASED;
					Key_Count = 0;
				}
			}
			else
			{
				Key_State = KEY_PRESSED;
				Key_Count = 0;
			}
		break;
			
		 default:

            Key_State = KEY_RELEASED;
            Key_Count = 0;

           break;
	}	
	return 0;
}
