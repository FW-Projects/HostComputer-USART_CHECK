#include "FW_Usart_Handle.h"
#include "crc.h"


uint8_t InverUint8(uint8_t byte) ;
uint16_t InverUint16(uint16_t word);


uint16_t crc16_modbus(uint8_t * data,uint16_t len)
{
	uint16_t POLY=0x8005;    //多项式系数去掉最高次幂系数
	uint16_t init=0xFFFF;    //初始值 
	
	while(len--)
	{
		uint8_t i;
		init=init^(InverUint8(*data)<<8);    //InverUint8(*data)初始数据反转
		for(i=0;i<8;i++)
		{
			if(init&0x8000)
			{
				init=(init<<1)^POLY;
			}
			else
			{
				init=(init<<1);
			}
		}
		
		data++;
		
	}
	return InverUint16(init);     //结果反转
}


uint8_t InverUint8(uint8_t byte) 
{
    // 分治式位交换（无循环，单周期操作）
    byte = (byte & 0xF0) >> 4 | (byte & 0x0F) << 4; // 交换高4位与低4位
    byte = (byte & 0xCC) >> 2 | (byte & 0x33) << 2; // 交换每4位中的2位组
    byte = (byte & 0xAA) >> 1 | (byte & 0x55) << 1; // 交换每2位中的单比特 
    return byte;
}

uint16_t InverUint16(uint16_t word)
{
    // 分拆为高低字节，独立反转后重组 
    uint8_t high_byte = InverUint8(word >> 8);    // 反转高8位
    uint8_t low_byte = InverUint8(word & 0xFF);   // 反转低8位
    return (low_byte << 8) | high_byte;            // 交换高低字节位置 
}

uint16_t crc_handler(uint8_t *in_buff)
{
	uint16_t crc_16value = 0x00;
	uint8_t out_buff[10];
	for (int i = 0; i < 10; i++) 
	{
		out_buff[i] = in_buff[i + 1];  // 索引偏移1
	}
	
	crc_16value = crc16_modbus(out_buff, 10);

	return crc_16value;
}