#include "stm32f10x.h"                  // Device header
#include "Delay.h"
#include "OLED.h"
#include "Serial.h"

uint8_t RX_Data;

int main(void)
{
	OLED_Init();
	Serial_Init();
	
	OLED_ShowString(1, 1, "Antonio");
	OLED_ShowString(1, 10, "Amadeus");

	OLED_ShowString(2, 1, "RX_Data:");
	
	while(1)
	{
		if(Serial_GetRXFlag() == 1)
		{
			RX_Data = Serial_GetRXData();
			Serial_SendByte(RX_Data);
			OLED_ShowHexNum(2, 9, RX_Data, 2);
		}
	}
}
