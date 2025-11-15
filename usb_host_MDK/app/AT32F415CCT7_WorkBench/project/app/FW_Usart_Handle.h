#ifndef _FW_USART_HANDLE_H
#define _FW_USART_HANDLE_H
#include "at32f415.h"
#include "stdbool.h"


#define PC_MAX_SEND_SIZE 22
#define PC_MAX_RECV_SIZE 22
#define PC_CRC_SIZE      4
#define PC_CHECK_HEAD(A,B)         ((A==0xD1)&&(B==0xF0)?TRUE:FALSE)

#define PC_HEAD1                0x00
#define PC_CMD1                 0x01
#define PC_CMD2                 0x02
#define PC_ID_H                 0x03
#define PC_ID_L                 0x04
#define PC_DATA_LEN_H           0x05
#define PC_DATA_LEN_L           0x06
#define PC_DATA1_LEN_H          0x07
#define PC_DATA1_LEN_L          0x08
#define PC_DATA2_LEN_H          0x09
#define PC_DATA2_LEN_L          0x0A
#define PC_DATA3_LEN_H          0x0B
#define PC_DATA3_LEN_L          0x0C
#define PC_DATA4_LEN_H          0x0D
#define PC_DATA4_LEN_L          0x0E
#define PC_DATA5_LEN_H          0x0F
#define PC_DATA5_LEN_L          0x10
#define PC_CRC32_1              0x11
#define PC_CRC32_2              0x12
#define PC_CRC32_3              0x13
#define PC_CRC32_4              0x14
#define PC_HEAD2                0x15
#define LOCAL_DEVECE_ID         0x01

uint32_t convert_data(const uint8_t *input_array, uint32_t *output_array,
                      uint32_t start_index, uint32_t end_index);
void RecvDataFromDV(uint8_t *in_rxbuff);


typedef struct
{
	bool Send_Finish_Flag;
	bool Communication_Finish_Flag;
	bool Communication_Error_Flag;
	bool key_send_flag;
	uint8_t led_times;
	uint8_t led_times1;
	uint8_t in_first;
	uint16_t key_time;
	uint16_t led_time;
	uint32_t check_crc_buff[PC_CRC_SIZE];
} FW_Usart_Handle;

extern FW_Usart_Handle sFW_t; 
extern uint8_t tx_data[22];

extern uint8_t rx_data[22];



uint8_t FW_Init(FW_Usart_Handle *FW);


#endif