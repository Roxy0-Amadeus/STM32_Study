#include "LED.h"
#include "stm32f10x.h"                  // Device header

#define LED_GPIO GPIOA
#define LED_GPIO_CLK RCC_APB2Periph_GPIOA
#define LED_GPIO_PIN GPIO_Pin_0 

void LED_Init(void)
{
	GPIO_InitTypeDef GPIO_InitStructure;
	
	RCC_APB2PeriphClockCmd(LED_GPIO_CLK, ENABLE);
	
	GPIO_SetBits(LED_GPIO, LED_GPIO_PIN);
	
	GPIO_InitStructure.GPIO_Mode = GPIO_Mode_Out_PP;
	GPIO_InitStructure.GPIO_Pin = LED_GPIO_PIN;
	GPIO_InitStructure.GPIO_Speed = GPIO_Speed_2MHz;
	GPIO_Init(LED_GPIO, &GPIO_InitStructure);
}

void LED_On(void)
{
	GPIO_ResetBits(LED_GPIO, LED_GPIO_PIN);
}

void LED_Off(void)
{
	GPIO_SetBits(LED_GPIO, LED_GPIO_PIN);
}

void LED_Toggle(void)
{
	LED_GPIO -> ODR ^= LED_GPIO_PIN;
}
