/* add user code begin Header */
/**
  **************************************************************************
  * @file     main.c
  * @brief    main program
  * change in 2025.11.6
  **************************************************************************
  *                       Copyright notice & Disclaimer
  *
  * The software Board Support Package (BSP) that is made available to
  * download from Artery official website is the copyrighted work of Artery.
  * Artery authorizes customers to use, copy, and distribute the BSP
  * software and its related documentation for the purpose of design and
  * development in conjunction with Artery microcontrollers. Use of the
  * software is governed by this copyright notice and the following disclaimer.
  *
  * THIS SOFTWARE IS PROVIDED ON "AS IS" BASIS WITHOUT WARRANTIES,
  * GUARANTEES OR REPRESENTATIONS OF ANY KIND. ARTERY EXPRESSLY DISCLAIMS,
  * TO THE FULLEST EXTENT PERMITTED BY LAW, ALL EXPRESS, IMPLIED OR
  * STATUTORY OR OTHER WARRANTIES, GUARANTEES OR REPRESENTATIONS,
  * INCLUDING BUT NOT LIMITED TO, THE IMPLIED WARRANTIES OF MERCHANTABILITY,
  * FITNESS FOR A PARTICULAR PURPOSE, OR NON-INFRINGEMENT.
  *
  **************************************************************************
  */
/* add user code end Header */

/* Includes ------------------------------------------------------------------*/
#include "at32f415_wk_config.h"
#include "wk_crc.h"
#include "wk_usart.h"
#include "wk_usb_otgfs.h"
#include "wk_wdt.h"
#include "wk_gpio.h"
#include "wk_system.h"

/* private includes ----------------------------------------------------------*/
/* add user code begin private includes */
#include "iap.h"
#include "tmt.h"
#include "key_handle.h"
#include "beep_handle.h"
#include "FW_Usart_Handle.h"
#include "usb_conf.h"
#include "usb_core.h"
#include "usbh_int.h"
#include "usbh_user.h"
#include "usbh_cdc_class.h"
#include "at32f415_board.h"
#include "crc.h"
#include "PC_comm_handle.h"
//#include "perf_counter.h"

/* add user code end private includes */

/* private typedef -----------------------------------------------------------*/
/* add user code begin private typedef */

/* add user code end private typedef */

/* private define ------------------------------------------------------------*/
/* add user code begin private define */
#define FEED_DOG_TIME 100
#define LED_HANDLE_TIME 100
#define USB_HOST_HANDLE_TIME 500
#define USB_SEND_TIME 50000
/* add user code end private define */

/* private macro -------------------------------------------------------------*/
/* add user code begin private macro */

/* add user code end private macro */

/* private variables ---------------------------------------------------------*/
/* add user code begin private variables */

	
static uint8_t while_n = 0x00;
/* add user code end private variables */

/* private function prototypes --------------------------------------------*/
/* add user code begin function prototypes */
otg_core_type otg_core_struct;
void usb_clock48m_select(usb_clk48_s clk_s);
void usb_gpio_config(void);
void usb_low_power_wakeup_config(void);

void iap_task(void);
void feed_dog_task(void);
void pc_task(void);
void beep_task(void);
void key_task(void);
void led_task(void);
void usb_host_task(void);
void clean_rxbuff(void);
/* add user code end function prototypes */

/* private user code ---------------------------------------------------------*/
/* add user code begin 0 */

/* add user code end 0 */

/**
  * @brief main function.
  * @param  none
  * @retval none
  */
int main(void)

{
  /* add user code begin 1 */
	nvic_vector_table_set(NVIC_VECTTAB_FLASH, 0x4000);
	
  /* add user code end 1 */

  /* system clock config. */
  wk_system_clock_config();

  /* config periph clock. */
  wk_periph_clock_config();

  /* nvic config. */
  wk_nvic_config();

  /* init gpio function. */
  wk_gpio_config();

  /* init usart2 function. */
//  wk_usart2_init();

  /* init usb_otgfs1 function. */
  wk_usb_otgfs1_init();

  /* init crc function. */
  wk_crc_init();

  /* init wdt function. */
  wk_wdt_init();

  /* add user code begin 2 */
  usb_gpio_config();
  
//  uart_print_init(115200);
  at32_board_init();
  
  /* timebase config. */
  wk_timebase_init();
  
  	/* enable otgfs clock */
  crm_periph_clock_enable(OTG_CLOCK, TRUE);
  
    /* select usb 48m clcok source */
//  usb_clock48m_select(USB_CLK_HEXT);
  usb_clock48m_select(USB_CLK_HICK);
  
  /* enable otgfs irq */
  nvic_irq_enable(OTG_IRQ, 0, 0);
  
   /* init usb */
  usbh_init(&otg_core_struct,
            USB_FULL_SPEED_CORE_ID,
            USB_ID,
            &uhost_cdc_class_handler,
            &usbh_user_handle);
  
//	tmt_init();
//  tmt.create(iap_task, IAP_HANDLE_TIME);
//  tmt.create(feed_dog_task, FEED_DOG_TIME);
//  tmt.create(key_task, KEY_TASK_TIME);
//  tmt.create(beep_task, BEEP_HANDLE_TIME);
//  tmt.create(led_task, LED_HANDLE_TIME);
//   tmt.create(usb_host_task, USB_HOST_HANDLE_TIME);
  
  FW_Init(&sFW_t);
//  iap_init();
//  BSP_UsartInit();
  gpio_bits_set(GPIOB, GPIO_PINS_14);
  gpio_bits_set(GPIOB, GPIO_PINS_13);
  gpio_bits_set(GPIOB, GPIO_PINS_12);
  
  clean_rxbuff();
  
  /* add user code end 2 */

  while(1)
  {
    /* add user code begin 3 */
		switch(while_n)
		{
			case 1:
				usb_host_task();
				break;
			case 2:
				sFW_t.key_time++;
			
				if(sFW_t.key_time > 100)	
				{
					key_task(); 
					sFW_t.key_time = 0x00;
				}
				break;
			case 3:
				sFW_t.led_time++;
				if(sFW_t.led_time > 0)
				{
					sFW_t.led_time = 0x00;
					led_task();
				}
				
				break;
			case 4:
				beep_handle();
				break;
			case 5:
//				pc_comm_handle();
				break;
			default:
				while_n = 0x00;
				break;
		}
		while_n++;
    /* add user code end 3 */
  }
}

  /* add user code begin 4 */
/**
  * @brief  this function config gpio.
  * @param  none
  * @retval none
  */
void usb_gpio_config(void)
{
  gpio_init_type gpio_init_struct;

  crm_periph_clock_enable(OTG_PIN_GPIO_CLOCK, TRUE);
  gpio_default_para_init(&gpio_init_struct);

  gpio_init_struct.gpio_drive_strength = GPIO_DRIVE_STRENGTH_STRONGER;
  gpio_init_struct.gpio_out_type  = GPIO_OUTPUT_PUSH_PULL;
  gpio_init_struct.gpio_mode = GPIO_MODE_MUX;
  gpio_init_struct.gpio_pull = GPIO_PULL_NONE;

}
/**
  * @brief  usb 48M clock select
  * @param  clk_s:USB_CLK_HICK, USB_CLK_HEXT
  * @retval none
  */
void usb_clock48m_select(usb_clk48_s clk_s)
{
  crm_clocks_freq_type clocks_struct;
  
  crm_clocks_freq_get(&clocks_struct);
  switch(clocks_struct.sclk_freq)
  {
    /* 48MHz */
    case 48000000:
      crm_usb_clock_div_set(CRM_USB_DIV_1);
      break;

    /* 72MHz */
    case 72000000:
      crm_usb_clock_div_set(CRM_USB_DIV_1_5);
      break;

    /* 96MHz */
    case 96000000:
      crm_usb_clock_div_set(CRM_USB_DIV_2);
      break;

    /* 120MHz */
    case 120000000:
      crm_usb_clock_div_set(CRM_USB_DIV_2_5);
      break;

    /* 144MHz */
    case 144000000:
      crm_usb_clock_div_set(CRM_USB_DIV_3);
      break;

    default:
      break;
  }
}

/**
  * @brief  usb delay millisecond function.
  * @param  ms: number of millisecond delay
  * @retval none
  */
void usb_delay_ms(uint32_t ms)
{
  /* user can define self delay function */
  delay_ms(ms);
}

/**
  * @brief  usb delay microsecond function.
  * @param  us: number of microsecond delay
  * @retval none
  */
void usb_delay_us(uint32_t us)
{
  delay_us(us);
}

void clean_rxbuff(void)
{
	for (int i = 0; i < 22; i++) 
	{
		rx_data[i] = 0x00; // 每个元素为索引的两倍
	}
}



/**
 * @brief  usb host task function
 * @param  none
 * @retval none
 */

void usb_host_task(void)
{
	static uint16_t usb_send_time = 50000;
	
	usbh_loop_handler(&otg_core_struct.host);
	
//	usb_send_time--;
//	if(usb_send_time == 0)
//	{
//		usb_send_time = 500;
//		cdc_start_reception(&otg_core_struct.host, (uint8_t *)rx_data, 22);
//	}
	if(sFW_t.key_send_flag == true)
	{
		//D1 10 05 02 00 00 00 00 00 00 CF 24 F0

			if(sFW_t.allow_send_flag == false)
			{
//				delay_ms(500);
				usb_send_time--;
				if(usb_send_time == 0x00)
				{
					cdc_start_transmission(&otg_core_struct.host, (uint8_t *)tx_data, 22);
				
					cdc_start_reception(&otg_core_struct.host, (uint8_t *)rx_data, 22);
					
					sFW_t.allow_send_flag = true;
					usb_send_time = 50000;
				}
				
			}

			if(sFW_t.send_times > 5)
			{
				sFW_t.send_times = 0;
				sFW_t.key_send_flag = false;
			}
	}
	
	RecvDataFromDV(rx_data);
	
}




/**
  * @brief  this function handles otgfs interrupt.
  * @param  none
  * @retval none
  */
void OTG_IRQ_HANDLER(void)
{
  usbh_irq_handler(&otg_core_struct);
}


/**
 * @brief  iap task function
 * @param  none
 * @retval none
 */
void iap_task(void)
{
  iap_command_handle();
}

/**
 * @brief  sensor task function(only for debug)
 * @param  none
 * @retval none
 */

void feed_dog_task(void)
{
  static bool first_in = false;
  if (first_in == false)
  {
    first_in = true;
    /* if enabled, please feed the dog through wdt_counter_reload() function */
    // wdt_enable();
  }
  wdt_counter_reload();
}


void key_task(void)
{
  key_handle();
}

void beep_task(void)
{
  beep_handle();
}

void led_task(void)
{
  if (sFW_t.Send_Finish_Flag == true) // 上发成功
  {
	  if(sFW_t.led_t < 2)
	  {
		  sFW_t.led_times++;
		  if(sFW_t.led_times < 30000)
			  gpio_bits_reset(GPIOB, GPIO_PINS_12);
		  else if(sFW_t.led_times > 30000)
			  gpio_bits_set(GPIOB, GPIO_PINS_12);
		  if(sFW_t.led_times > 60000)
		  {
			  sFW_t.led_t++;
			  sFW_t.led_times = 0;
		  }
	  }
  }

  if (sFW_t.Communication_Finish_Flag == true) // 通讯成功
  {
    gpio_bits_reset(GPIOB, GPIO_PINS_13);
  }
  else
  {
    gpio_bits_set(GPIOB, GPIO_PINS_13);
  }

  if (sFW_t.Communication_Error_Flag == true)
  {
    if (sFW_t.led_times1 == 0)
    {
      sFW_t.led_times1 = 1;
      gpio_bits_reset(GPIOB, GPIO_PINS_14);
    }
    if (sFW_t.led_times1 == 1)
    {
      sFW_t.led_times1 = 0;
      gpio_bits_set(GPIOB, GPIO_PINS_14);
    }
  }
  else
  {
    gpio_bits_set(GPIOF, GPIO_PINS_6);
  }
}


  /* add user code end 4 */
