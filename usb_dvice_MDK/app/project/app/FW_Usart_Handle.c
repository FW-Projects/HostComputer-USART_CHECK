#include "FW_Usart_Handle.h"

FW_Usart_Handle sFW_t;

uint8_t FW_Init(FW_Usart_Handle *FW)
{
	FW->Send_Finish_Flag = 0;
	FW->Communication_Finish_Flag = 0;
	FW->Communication_Error_Flag = 0;
	FW->led_times = 0xff;
	FW->led_times1 = 0x00;
	FW->key_send_flag = 0x00;
	FW->in_first = 0x00;
	return 0;
}
