#include "FW_Usart_Handle.h"
#include "crc.h"
#include "at32_usart.h"
#include "PC_comm_handle.h"
//D1 00 05 02 00 00 00 00 00 00  0F E9 F0
uint8_t tx_data[13] = {0xD1, 0x00, 0x05, 0x02, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x0F, 0xE9, 0xF0};
uint8_t rx_data[13];
	


uint32_t convert_data(const uint8_t *input_array, uint32_t *output_array,
                      uint32_t start_index, uint32_t end_index);
void RecvDataFromDV(uint8_t *in_rxbuff);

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
	FW->key_time = 0x00;
	FW->led_time = 0x00;
	FW->send_times = 0x00;
	FW->allow_send_flag = 0;
	FW->led_time = 0;
	return 0;
}
void RecvDataFromDV(uint8_t *in_rxbuff)
{
	static uint16_t crc_value;

//    if (sizeof(*in_rxbuff) == PC_MAX_RECV_SIZE)
//    {
		//D1 00 06 02 02 F0 46 00 00 00 A5 FD F0
        if (PC_CHECK_HEAD(in_rxbuff[PC_HEAD1], in_rxbuff[PC_HEAD2]))
        {
            /* crc check */
			crc_value = crc_handler(in_rxbuff);

            if (in_rxbuff[PC_CRC16_1] == ((crc_value >> 8) & 0xff) &&
                in_rxbuff[PC_CRC16_2] == (crc_value & 0xff))
            {
                /* connect PC */
                if (in_rxbuff[PC_ADDR] == 0x00 && in_rxbuff[PC_CMD2] == 0x06 && in_rxbuff[PC_ID_H] == LOCAL_DEVECE_ID)
                {
                    sFW_t.Communication_Finish_Flag = true;
                    sFW_t.Communication_Error_Flag = false;
                }
                else
                {
                    sFW_t.Communication_Finish_Flag = false;
                    sFW_t.Communication_Error_Flag = true;
                    sFW_t.led_times1 = 0x00;
					sFW_t.in_first = false;
                }
            }
        }
//    }
}

uint32_t convert_data(const uint8_t *input_array, uint32_t *output_array,
                      uint32_t start_index, uint32_t end_index)
{
    if (input_array == NULL || output_array == NULL)
    {
        return 0;
    }

    if (start_index > end_index)
    {
        return 0;
    }

    uint32_t byte_count = end_index - start_index + 1;
    const uint8_t *ptr = &input_array[start_index];
    uint32_t i;
    uint32_t output_index = 0;

    for (i = 0; i < byte_count / 4; i++)
    {
        output_array[output_index++] = (ptr[0] << 24) | (ptr[1] << 16) | (ptr[2] << 8) | ptr[3];
        ptr += 4;
    }

    if (byte_count % 4 != 0)
    {
        uint32_t word = 0;
        uint8_t remaining = byte_count % 4;

        for (uint8_t j = 0; j < remaining; j++)
        {
            word |= ptr[j] << (24 - (j * 8));
        }

        output_array[output_index++] = word;
    }
 

    return output_index;
}