#include "stm32f10x.h"                  // Device header
#include "Delay.h"
#include "OLED.h"
#include "Serial.h"
#include "Key.h"

uint8_t KeyNum;

int main(void)
{
	uint8_t Serial_TXPacket[4] = {0x01, 0x02, 0x03, 0x04};
	uint8_t Serial_RXData[4] = {0};
	
	Key_Init();
	OLED_Init();
	Serial_Init();
	
	OLED_ShowString(1, 1, "Antonio");
	OLED_ShowString(1, 10, "Amadeus");
	
	Serial_Set_TXPacket(Serial_TXPacket, 4);
	
	
	while(1)
	{
		KeyNum = Key_Scan();
		
		if(KeyNum == 1)
		{
			for(uint8_t i = 0; i < 4; i++)
			{
				Serial_TXPacket[i]++;
			}
			
			Serial_Set_TXPacket(Serial_TXPacket, 4);
			
			Serial_SendPacket();
			
			OLED_ShowHexNum(3, 1, Serial_TXPacket[0], 2);
			OLED_ShowHexNum(3, 4, Serial_TXPacket[1], 2);
			OLED_ShowHexNum(3, 7, Serial_TXPacket[2], 2);
			OLED_ShowHexNum(3, 10, Serial_TXPacket[3], 2);
		}
		
		if(Serial_GetRXFlag() == 1)
		{
			Serial_Get_RXPacket(Serial_RXData, 4);
			
			OLED_ShowHexNum(2, 1, Serial_RXData[0], 2);
			OLED_ShowHexNum(2, 4, Serial_RXData[1], 2);
			OLED_ShowHexNum(2, 7, Serial_RXData[2], 2);
			OLED_ShowHexNum(2, 10, Serial_RXData[3], 2);
		}
		Delay_ms(1);
	}
}
