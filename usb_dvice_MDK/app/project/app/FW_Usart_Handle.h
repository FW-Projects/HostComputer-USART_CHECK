#ifndef _FW_USART_HANDLE_H
#define _FW_USART_HANDLE_H
#include "at32f421.h"
#include "stdbool.h"


typedef struct
{
	bool Send_Finish_Flag;
	bool Communication_Finish_Flag;
	bool Communication_Error_Flag;
	bool key_send_flag;
	uint8_t led_times;
	uint8_t led_times1;
	uint8_t in_first;
} FW_Usart_Handle;

extern FW_Usart_Handle sFW_t;

uint8_t FW_Init(FW_Usart_Handle *FW);


#endif