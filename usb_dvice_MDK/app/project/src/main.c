/* add user code begin Header */
/**
 **************************************************************************
 * @file     main.c
 * @brief    main program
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
#include "at32f421_wk_config.h"
#include "wk_crc.h"
#include "wk_usart.h"
#include "wk_wdt.h"
#include "wk_gpio.h"
#include "wk_system.h"

/* private includes ----------------------------------------------------------*/
/* add user code begin private includes */
#include "iap.h"
#include "tmt.h"
#include "pc_comm_handle.h"
#include "perf_counter.h"
#include "EventRecorder.h"
#include "key_handle.h"
#include "beep_handle.h"
#include "FW_Usart_Handle.h"
#include "crc.h"
/* add user code end private includes */

/* private typedef -----------------------------------------------------------*/
/* add user code begin private typedef */

/* add user code end private typedef */

/* private define ------------------------------------------------------------*/
/* add user code begin private define */
#define FEED_DOG_TIME 100
#define LED_HANDLE_TIME 500
/* add user code end private define */

/* private macro -------------------------------------------------------------*/
/* add user code begin private macro */

/* add user code end private macro */

/* private variables ---------------------------------------------------------*/
/* add user code begin private variables */


/* add user code end private variables */

/* private function prototypes --------------------------------------------*/
/* add user code begin function prototypes */
void iap_task(void);
void feed_dog_task(void);
void pc_task(void);
void beep_task(void);
void key_task(void);
void led_task(void);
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

  /* timebase config. */
  wk_timebase_init();

  /* init gpio function. */
  wk_gpio_config();

  /* init usart1 function. */
  wk_usart1_init();

  /* init crc function. */
  wk_crc_init();

  /* init wdt function. */
  wk_wdt_init();

  /* add user code begin 2 */
  tmt_init();
  tmt.create(iap_task, IAP_HANDLE_TIME);
  tmt.create(feed_dog_task, FEED_DOG_TIME);
  tmt.create(pc_task, PC_HANDLE_TIME);
  tmt.create(key_task, KEY_TASK_TIME);
  tmt.create(beep_task, BEEP_HANDLE_TIME);
  tmt.create(led_task, LED_HANDLE_TIME);
  FW_Init(&sFW_t);
  init_cycle_counter(true);
  EventRecorderInitialize(0, 1);
  iap_init();
  BSP_UsartInit();
  gpio_bits_set(GPIOA, GPIO_PINS_12);
  gpio_bits_set(GPIOF, GPIO_PINS_6); 
  gpio_bits_set(GPIOA, GPIO_PINS_11);
  
  // printf("debug log\r\n");
  /* add user code end 2 */

  while(1)
  {
    /* add user code begin 3 */
    tmt.run();
    /* add user code end 3 */
  }
}

  /* add user code begin 4 */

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


void pc_task(void)
{
	
	pc_comm_handle();
	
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
    if (sFW_t.led_times == 0 || sFW_t.led_times == 2)
    {
      sFW_t.led_times++;
      gpio_bits_reset(GPIOA, GPIO_PINS_12);
    }
    else if (sFW_t.led_times == 1 || sFW_t.led_times == 3)
    {
		gpio_bits_set(GPIOA, GPIO_PINS_12);
		if(sFW_t.led_times == 3)
			sFW_t.led_times = 0xff;
		else
			sFW_t.led_times++;
    }
    else
      sFW_t.led_times = 0xff;
  }

  if (sFW_t.Communication_Finish_Flag == true) // 通讯成功
  {
    gpio_bits_reset(GPIOA, GPIO_PINS_11);
  }
  else
  {
    gpio_bits_set(GPIOA, GPIO_PINS_11);
  }

  if (sFW_t.Communication_Error_Flag == true)
  {
    if (sFW_t.led_times1 == 0)
    {
      sFW_t.led_times1 = 1;
      gpio_bits_reset(GPIOF, GPIO_PINS_6);
    }
    if (sFW_t.led_times1 == 1)
    {
      sFW_t.led_times1 = 0;
      gpio_bits_set(GPIOF, GPIO_PINS_6);
    }
  }
  else
  {
    gpio_bits_set(GPIOF, GPIO_PINS_6);
  }
}

/* add user code end 4 */
