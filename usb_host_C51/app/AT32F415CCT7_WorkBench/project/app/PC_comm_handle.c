#include "PC_comm_handle.h"
#include "iap.h"
#include "wk_usart.h"
#include "FW_Usart_Handle.h"
#include "crc.h"
PC_DATA_t pc_data;

pc_event_e pc_event = PC_END_EVENT;

static void RecvDataFromPC(PC_DATA_t *pc);
static void WriteDataToPC(PC_DATA_t *pc,
                          uint8_t addr, uint8_t cmd_2,
                          uint8_t id, 
                          uint16_t data_1, uint8_t data1_unit,
						  uint16_t data_2, uint8_t data2_unit);
void pc_event_handle(void);

void pc_comm_handle(void)
{
    static uint8_t time = 0;
    if (sFW_t.key_send_flag == true)
    {
        time++;
        if (time >= 5) // Ò»Ö±·¢ËÍ
        {
            pc_event_handle();
            time = 0;
			sFW_t.key_send_flag = false;
        }
    }
//    RecvDataFromDV(pc_data.rx_buff);
	RecvDataFromPC(&pc_data);
}


//void RecvDataFromDV(uint8_t *in_rxbuff)
static void RecvDataFromPC(PC_DATA_t *pc)
{
	static uint16_t crc_value;
	   pc->read_size = usart_receiveData(PC_USART, pc->rx_buff);

//    if (sizeof(*in_rxbuff) == PC_MAX_RECV_SIZE)
//    {
		//D1 10 06 02 01 7C 43 00 00 00 45 21 F0
        if (PC_CHECK_HEAD(pc->rx_buff[PC_HEAD1], pc->rx_buff[PC_HEAD2]))
        {
            /* crc check */
			crc_value = crc_handler(pc->rx_buff);

            if (pc->rx_buff[PC_CRC16_1] == ((crc_value >> 8) & 0xff) &&
                pc->rx_buff[PC_CRC16_2] == (crc_value & 0xff))
            {
                /* connect PC */
                if (pc->rx_buff[PC_ADDR] == 0x10 && pc->rx_buff[PC_CMD2] == 0x06 && pc->rx_buff[PC_ID_H] == LOCAL_DEVECE_ID)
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




void pc_event_handle(void)
{
    static uint8_t send_times = 0x00;
	 WriteDataToPC(&pc_data, 0x10, 0x05, 0x02, 0x0000, 0x00, 0x0000, 0x00);
	//D1 10 05 02 00 00 00 00 00 00 CF 24 F0
	send_times++;
	if (send_times > 2)
	{
		sFW_t.Send_Finish_Flag = true;
		sFW_t.led_times = 0x00;
		sFW_t.key_send_flag = false;
		send_times = 0x00;
	}
}

static void WriteDataToPC(PC_DATA_t *pc,
                          uint8_t addr, uint8_t cmd_2,
                          uint8_t id, 
                          uint16_t data_1, uint8_t data1_unit,
						  uint16_t data_2, uint8_t data2_unit)
{
    static uint16_t crc_value;
    pc->tx_buff[PC_HEAD1] = PC_HEAD_1;
    pc->tx_buff[PC_ADDR] = addr;
    pc->tx_buff[PC_CMD2] = cmd_2;
    pc->tx_buff[PC_ID_H] = id ;
    pc->tx_buff[PC_DATA1_LEN_H] = (uint8_t)((data_1 >> 8) & 0xff);
    pc->tx_buff[PC_DATA1_LEN_L] = (uint8_t)((data_1 & 0XFF));
	pc->tx_buff[PC_DATA1_UNIT] = data1_unit;
    pc->tx_buff[PC_DATA2_LEN_H] = (uint8_t)((data_2 >> 8) & 0xff);
    pc->tx_buff[PC_DATA2_LEN_L] = (uint8_t)((data_2 & 0XFF));
    pc->tx_buff[PC_DATA2_UNIT] = data2_unit;
	
	crc_value = crc_handler(pc->tx_buff);

    pc->tx_buff[PC_CRC16_1] = ((crc_value >> 8) & 0xff);
    pc->tx_buff[PC_CRC16_2] = (crc_value & 0xff);
    pc->tx_buff[PC_HEAD2] = PC_HEAD_2;
    /* send data */
    usart_sendData(PC_USART, pc->tx_buff, PC_MAX_SEND_SIZE);
}

