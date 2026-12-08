#include "stm32f10x.h"                  // Device header
#include "Delay.h"
#include "OLED.h"
#include "Serial.h"

int main(void)
{
	OLED_Init();
	Serial_Init();
	
	OLED_ShowString(1, 1, "Antonio");
	OLED_ShowString(1, 10, "Amadeus");

	Serial_SendByte(0x41);
	
	uint8_t MyArray[] = {'A', 'n', 't', 'o', 'n', 'i', 'o'};
	
	Serial_SendArray(MyArray, 7);
	Serial_SendString("Amadeus\r\n");
	
	Serial_SendNumber(12345, 5);
	
	printf("Num = %d\r\n", 666);
	
	char String[100];
	sprintf(String, "Num = %d\r\n", 666);
	Serial_SendString(String);
	
	Serial_Printf("Num = %d\r\n", 666);
	
	while(1)
	{
		
	}
}
