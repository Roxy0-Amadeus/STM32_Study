#include "stm32f10x.h"                  // Device header
#include "OLED.h"
#include "Serial.h"
#include "Key.h"
#include "LED.h"
#include <string.h>


int main(void)
{
	NVIC_PriorityGroupConfig(NVIC_PriorityGroup_2);
	
	char Serial_Text[100] = {0};
	
	OLED_Init();
	LED_Init();
	Serial_Init();
		
	OLED_ShowString(1, 1, "Antonio");
	OLED_ShowString(1, 10, "Amadeus");
	
	while(1)
	{
		if(Serial_GetRXFlag() == 1)
		{
			Serial_Get_RXPacket(Serial_Text, sizeof(Serial_Text));
			
			OLED_ShowString(2, 1, "                ");
			OLED_ShowString(2, 1, Serial_Text);
			
			if(strcmp(Serial_Text, "LED_ON") == 0)
			{
				LED_On();
				Serial_SendString("LED_ON_OK\r\n");
				OLED_ShowString(3, 1, "                ");
				OLED_ShowString(3, 1, "LED_ON_OK");
			}
			
			else if(strcmp(Serial_Text, "LED_OFF") == 0)
			{
				LED_Off();
				Serial_SendString("LED_OFF_OK\r\n");
				OLED_ShowString(3, 1, "                ");
				OLED_ShowString(3, 1, "LED_OFF_OK");
			}
			else
			{
				Serial_SendString("ERROR_COMMAND\r\n");
				OLED_ShowString(3, 1, "                ");
				OLED_ShowString(3, 1, "ERROR_COMMAND");
			}
		}
	}
}
