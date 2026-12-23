#include "stm32f10x.h"                  // Device header
#include "Delay.h"
#include "OLED.h"

int main(void)
{
	OLED_Init();
	
	OLED_ShowString(1, 1, "Amtonio");
	OLED_ShowString(4, 10, "Amadeus");
	OLED_ShowString(2, 10, "(*^_^*)");
	OLED_ShowString(3, 1, "<(TVT)>"); 
	
	while(1)
	{
		
	}
}
