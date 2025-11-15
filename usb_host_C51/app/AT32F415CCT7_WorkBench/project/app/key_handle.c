#include "key_handle.h"
#include "beep_handle.h"
#include "cmsis_armclang.h"
#include "FW_Usart_Handle.h"
KEY_DEFINE(key_send, GPIOB, GPIO_PINS_10, 0);
KEY_DEFINE(key_reset, GPIOB, GPIO_PINS_11, 0);

#define KEY_COUNT 2
key_obj *keys[KEY_COUNT] = {&key_send, &key_reset};
key_event_t key_event[KEY_COUNT];

void handle_key_events(void)
{
	static bool first_in = false;

	if (first_in == false)
	{
		first_in = true;
		key_set_scan_interval(KEY_TASK_TIME);
		key_set_timing_simple(&key_send, KEY_TASK_TIME, 65535, 0, 0);
		key_set_timing_simple(&key_reset, KEY_TASK_TIME, 65535, 0, 0);
	}
	for (int i = 0; i < KEY_COUNT; i++)
	{
		key_event[i] = key_event_check(keys[i]);
	}

	if (key_event[0] != KEY_NONE)
	{
		switch (key_event[0])
		{
		case KEY_SHORT_PRESS:
		{
			sFW_t.key_send_flag = true;
			sFW_t.Communication_Finish_Flag = false;
			sFW_t.Communication_Error_Flag = false;
			sFW_t.in_first = false;
			sFW_t.led_t = 0;
			break;
		}
		case KEY_LONG_PRESS_CONTINUE:
			break;
		}
	}
	if (key_event[1] != KEY_NONE)
	{                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                    
		switch (key_event[1])
		{
		case KEY_SHORT_PRESS:
		{
			sFW_t.Send_Finish_Flag = false;
			sFW_t.Communication_Finish_Flag = false;
			sFW_t.Communication_Error_Flag = false;
			sFW_t.in_first = false;
			sFW_t.led_times = 0xff;
			sFW_t.led_times1 = 0xff;
			for (int i = 0; i < 22; i++) {
			rx_data[i] = 0x00; // 每个元素为索引的两倍
			}
//			rx_data = {0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00};
			gpio_bits_set(GPIOB, GPIO_PINS_14);
			gpio_bits_set(GPIOB, GPIO_PINS_13);
			gpio_bits_set(GPIOB, GPIO_PINS_12);
			break;
		}
		case KEY_LONG_PRESS_CONTINUE:
			break;
		default:
			break;
		}
	}
}

void key_handle(void)
{
	handle_key_events();
}
