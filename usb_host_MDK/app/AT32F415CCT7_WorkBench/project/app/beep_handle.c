
#include "beep_handle.h"
#include "FW_Usart_Handle.h"
void beep_handle(void)
{
	static uint16_t beep_run_time = 500;
	static uint8_t beep_warning_time = 10;
	static uint8_t beep_times = 0x00;
	beep_run_time--;

	if (!beep_run_time)
	{
		beep_run_time = 1000;
	
		BeepProc(&sbeep);
		
		if(sFW_t.Communication_Finish_Flag == true)  //通讯成功
		{
			if(sFW_t.in_first == false)
			{
				beep_warning_time--;
				if (!beep_warning_time)
				{
					beep_warning_time = 20;
					sbeep.status = BEEP_LONG;
					beep_times++;
					if(beep_times > 1)
					{
						sFW_t.in_first = true;
						beep_times = 0X00;
					}
					
				}
			}
			
		}
	}
	
}
