#include "Serial.h"
#include "stm32f10x.h"                  // Device header
#include <stdio.h>
#include <stdarg.h>

#define SERIAL_PACKET_SIZE 100U
#define SERIAL_QUEUE_SIZE 16U

static volatile char Serial_RXPacket[SERIAL_PACKET_SIZE];

static volatile char Serial_CommandQueue
	[SERIAL_QUEUE_SIZE][SERIAL_PACKET_SIZE];

static volatile uint8_t Serial_QueueHead = 0;
static volatile uint8_t Serial_QueueTail = 0;

static volatile uint16_t Serial_QueueDropCount = 0;

void Serial_Init(void)
{
	RCC_APB2PeriphClockCmd(RCC_APB2Periph_USART1,ENABLE);
	RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOA, ENABLE);
	
	GPIO_InitTypeDef GPIO_InitStructure;
	GPIO_InitStructure.GPIO_Mode = GPIO_Mode_AF_PP;
	GPIO_InitStructure.GPIO_Pin = GPIO_Pin_9;
	GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
	GPIO_Init(GPIOA, &GPIO_InitStructure);
	
	GPIO_InitStructure.GPIO_Mode = GPIO_Mode_IPU;
	GPIO_InitStructure.GPIO_Pin = GPIO_Pin_10;
	GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
	GPIO_Init(GPIOA, &GPIO_InitStructure);
	
	USART_InitTypeDef USART_InitStructure;
	USART_InitStructure.USART_BaudRate = 9600;
	USART_InitStructure.USART_HardwareFlowControl = USART_HardwareFlowControl_None;
	USART_InitStructure.USART_Mode = USART_Mode_Tx | USART_Mode_Rx;
	USART_InitStructure.USART_Parity = USART_Parity_No;
	USART_InitStructure.USART_StopBits = USART_StopBits_1;
	USART_InitStructure.USART_WordLength = USART_WordLength_8b;
	USART_Init(USART1, &USART_InitStructure);
	
	USART_ITConfig(USART1, USART_IT_RXNE, ENABLE);
	
	NVIC_InitTypeDef NVIC_InitStructure;
	NVIC_InitStructure.NVIC_IRQChannel = USART1_IRQn;
	NVIC_InitStructure.NVIC_IRQChannelCmd = ENABLE;
	NVIC_InitStructure.NVIC_IRQChannelPreemptionPriority = 1;
	NVIC_InitStructure.NVIC_IRQChannelSubPriority = 1;
	NVIC_Init(&NVIC_InitStructure);
	
	USART_Cmd(USART1, ENABLE);
}

void Serial_SendByte(uint8_t Byte)
{
	while (USART_GetFlagStatus(USART1, USART_FLAG_TXE) == RESET);
	
	USART_SendData(USART1, Byte);
}

void Serial_SendArray(const uint8_t *Array, uint16_t Length)
{
	uint16_t i;
	
	for (i = 0; i < Length; i++)
	{
		Serial_SendByte(Array[i]);
	}
}

void Serial_SendString(const char *String)
{
	while(*String != '\0')
	{
		Serial_SendByte((uint8_t)*String);
		String++;
	}
}

uint32_t Serial_Pow(uint32_t X, uint32_t Y)
{
	uint32_t Result = 1;
	while (Y--)
	{
		Result *= X;
	}
	return Result;
}

void Serial_SendNumber(uint32_t Number, uint8_t Length)
{
	uint8_t i;
	for(i = 0;i < Length; i++)
	{
		Serial_SendByte(Number / Serial_Pow(10, Length - i - 1) % 10 + '0');
	}
}

//重定向Printf()到串口
int fputc(int ch, FILE *f)
{
	Serial_SendByte(ch);
	
	return ch;
}

void Serial_Printf(char *format, ...)
{
	char String[100];
	va_list arg;
	va_start(arg, format);
	vsnprintf(String,sizeof(String), format, arg);
	va_end(arg);
	Serial_SendString(String);
}

uint8_t Serial_Get_RXPacket(char *Data, uint16_t Length)
{
	uint8_t Tail;
	uint16_t i;
	
	if(Data == 0 || Length == 0)
		return 0;
	
	if(Serial_QueueHead == Serial_QueueTail)
		return 0;
	
	Tail = Serial_QueueTail;
	
	i = 0;
	
	while(
		i < Length - 1&&
		i < SERIAL_PACKET_SIZE - 1&&
		Serial_CommandQueue[Tail][i] != '\0')
	{
		Data[i] = Serial_CommandQueue[Tail][i];
		i++;
	}
	
	Data[i] = '\0';
	
	Tail++;
	
	if(Tail >= SERIAL_QUEUE_SIZE)
		Tail = 0;
	
	Serial_QueueTail = Tail;
	
	return 1;
}

uint8_t Serial_ReceiveByte(void)
{
	return (uint8_t)USART_ReceiveData(USART1);
}

uint16_t Serial_GetQueueDropCount(void)
{
	return Serial_QueueDropCount;
}

static uint8_t Serial_QueuePush(uint8_t Length)
{
	uint8_t NextHead;
	uint8_t i;
	
	NextHead = Serial_QueueHead + 1;
	
	if(Length == 0 || Length >= SERIAL_PACKET_SIZE)
		return 0;
	
	if(NextHead >= SERIAL_QUEUE_SIZE)
		NextHead = 0;
	
	if(NextHead == Serial_QueueTail)
	{
		if(Serial_QueueDropCount < 65535U)
			Serial_QueueDropCount++;
		
		return 0;
	}
	
	for(i = 0; i < Length; i++)
	{
		Serial_CommandQueue[Serial_QueueHead][i] = 
			Serial_RXPacket[i];
	}
	
	Serial_CommandQueue[Serial_QueueHead][Length] = '\0';
	
	Serial_QueueHead = NextHead;
	
	return 1;
}

void USART1_IRQHandler(void)
{
	static uint8_t RXState = 0;
	static uint8_t RXCount = 0;
	
	if(USART_GetITStatus(USART1, USART_IT_RXNE) == SET)
	{
		uint8_t RX_Data = USART_ReceiveData(USART1);
		
		switch(RXState)
		{
			case 0:
				if(RX_Data == '@')
				{
					RXCount = 0;
					RXState = 1;
				}
			break;
			
			case 1:
				if(RX_Data == '\r')
				{
					RXState = 2;
				}
				else if(RXCount < sizeof(Serial_RXPacket) - 1)
				{
					Serial_RXPacket[RXCount++] = RX_Data;
				}
				else
				{
					RXState = 3;
					RXCount = 0;
				}
			break;
			
			case 2:
				if(RX_Data == '\n')
				{
					Serial_RXPacket[RXCount] = '\0';
					
					(void)Serial_QueuePush(RXCount);
					
					RXCount = 0;
					RXState = 0;
				}
				else if(RX_Data == '@')
				{
					RXCount = 0;
					RXState = 1;
				}
				else
				{
					RXCount = 0;
					RXState = 3;
				}
			break;
			
			case 3:
				if(RX_Data == '\n')
				{
					RXCount = 0;
					RXState = 0;
				}
			break;
			
			default:
				RXState = 0;
				RXCount = 0;
			break;
		}
	}
}
