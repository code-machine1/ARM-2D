/* add user code begin Header */
/**
 ******************************************************************************
 * File Name          : freertos_app.c
 * Description        : Code for freertos applications
 */
/* add user code end Header */

/* Includes ------------------------------------------------------------------*/
#include "freertos_app.h"

/* private includes ----------------------------------------------------------*/
/* add user code begin private includes */

/* add user code end private includes */

/* private typedef -----------------------------------------------------------*/
/* add user code begin private typedef */
#define FEED_DOG_TASK_TIME 100
/* add user code end private typedef */

/* private define ------------------------------------------------------------*/
/* add user code begin private define */

/* add user code end private define */

/* private macro -------------------------------------------------------------*/
/* add user code begin private macro */

/* add user code end private macro */

/* private variables ---------------------------------------------------------*/
/* add user code begin private variables */

/* add user code end private variables */

/* private function prototypes --------------------------------------------*/
/* add user code begin function prototypes */

/* add user code end function prototypes */

/* private user code ---------------------------------------------------------*/
/* add user code begin 0 */

/* add user code end 0 */

/* task handler */
TaskHandle_t pc_task_handle;
TaskHandle_t get_voltage_task_handle;
TaskHandle_t key_task_handle;
TaskHandle_t beep_task_handle;
TaskHandle_t ina226_task_handle;
TaskHandle_t output_task_handle;
TaskHandle_t iap_task_handle;
TaskHandle_t wtd_task_handle;
TaskHandle_t lcd_task_handle;
TaskHandle_t test_task_handle;

/* queue handler */
QueueHandle_t adc_value_handle;
QueueHandle_t ina226_value_handle;

/* Idle task control block and stack */
static StackType_t idle_task_stack[configMINIMAL_STACK_SIZE];
static StackType_t timer_task_stack[configTIMER_TASK_STACK_DEPTH];

static StaticTask_t idle_task_tcb;
static StaticTask_t timer_task_tcb;

/* External Idle and Timer task static memory allocation functions */
extern void vApplicationGetIdleTaskMemory( StaticTask_t ** ppxIdleTaskTCBBuffer, StackType_t ** ppxIdleTaskStackBuffer, uint32_t *pulIdleTaskStackSize );
extern void vApplicationGetTimerTaskMemory( StaticTask_t ** ppxTimerTaskTCBBuffer, StackType_t ** ppxTimerTaskStackBuffer, uint32_t * pulTimerTaskStackSize );

/*
  vApplicationGetIdleTaskMemory gets called when configSUPPORT_STATIC_ALLOCATION
  equals to 1 and is required for static memory allocation support.
*/
void vApplicationGetIdleTaskMemory( StaticTask_t ** ppxIdleTaskTCBBuffer, StackType_t ** ppxIdleTaskStackBuffer, uint32_t *pulIdleTaskStackSize )
{
  *ppxIdleTaskTCBBuffer = &idle_task_tcb;
  *ppxIdleTaskStackBuffer = &idle_task_stack[0];
  *pulIdleTaskStackSize = (uint32_t)configMINIMAL_STACK_SIZE;
}
/*
  vApplicationGetTimerTaskMemory gets called when configSUPPORT_STATIC_ALLOCATION
  equals to 1 and is required for static memory allocation support.
*/
void vApplicationGetTimerTaskMemory( StaticTask_t ** ppxTimerTaskTCBBuffer, StackType_t ** ppxTimerTaskStackBuffer, uint32_t * pulTimerTaskStackSize )
{
  *ppxTimerTaskTCBBuffer = &timer_task_tcb;
  *ppxTimerTaskStackBuffer = &timer_task_stack[0];
  *pulTimerTaskStackSize = (uint32_t)configTIMER_TASK_STACK_DEPTH;
}

/* add user code begin 1 */

/* add user code end 1 */

/**
  * @brief  initializes all task.
  * @param  none
  * @retval none
  */
void freertos_task_create(void)
{
  /* create pc_task task */
  xTaskCreate(pc_func,
              "pc_task",
              128,
              NULL,
              0,
              &pc_task_handle);

  /* create get_voltage_task task */
  xTaskCreate(get_voltage_func,
              "get_voltage_task",
              128,
              NULL,
              0,
              &get_voltage_task_handle);

  /* create key_task task */
  xTaskCreate(key_func,
              "key_task",
              128,
              NULL,
              0,
              &key_task_handle);

  /* create beep_task task */
  xTaskCreate(beep_func,
              "beep_task",
              128,
              NULL,
              0,
              &beep_task_handle);

  /* create ina226_task task */
  xTaskCreate(ina226_func,
              "ina226_task",
              128,
              NULL,
              0,
              &ina226_task_handle);

  /* create output_task task */
  xTaskCreate(output_func,
              "output_task",
              128,
              NULL,
              0,
              &output_task_handle);

  /* create iap_task task */
  xTaskCreate(iap_func,
              "iap_task",
              128,
              NULL,
              0,
              &iap_task_handle);

  /* create wtd_task task */
  xTaskCreate(wtd_func,
              "wtd_task",
              128,
              NULL,
              0,
              &wtd_task_handle);

  /* create lcd_task task */
  xTaskCreate(lcd_func,
              "lcd_task",
              18432,
              NULL,
              0,
              &lcd_task_handle);

  /* create test_task task */
  xTaskCreate(test_func,
              "test_task",
              128,
              NULL,
              0,
              &test_task_handle);
}

/**
  * @brief  initializes all queue.
  * @param  none
  * @retval none
  */
void freertos_queue_create(void)
{
  /* Create the adc_value, storing the returned handle in the xQueue variable. */
  adc_value_handle = xQueueCreate(16, sizeof(uint16_t));

  /* Create the ina226_value, storing the returned handle in the xQueue variable. */
  ina226_value_handle = xQueueCreate(16, sizeof(uint16_t));
}

/**
  * @brief  freertos init and begin run.
  * @param  none
  * @retval none
  */
void wk_freertos_init(void)
{
  /* add user code begin freertos_init 0 */
  /* add user code end freertos_init 0 */

  /* enter critical */
  taskENTER_CRITICAL();

  freertos_queue_create();
  freertos_task_create();
	
  /* add user code begin freertos_init 1 */
  /* add user code end freertos_init 1 */

  /* exit critical */
  taskEXIT_CRITICAL();

  /* start scheduler */
  vTaskStartScheduler();
}

/**
  * @brief pc_task function.
  * @param  none
  * @retval none
  */
void pc_func(void *pvParameters)
{
  /* add user code begin pc_func 0 */
  /* add user code end pc_func 0 */

  /* add user code begin pc_func 2 */
  BSP_UsartInit();
  /* add user code end pc_func 2 */

  /* Infinite loop */
  while(1)
  {
  /* add user code begin pc_func 1 */
    pc_comm_handle();
    vTaskDelay(PC_HANDLE_TIME);
    /* add user code end pc_func 1 */
  }
}


/**
  * @brief get_voltage_task function.
  * @param  none
  * @retval none
  */
void get_voltage_func(void *pvParameters)
{
  /* add user code begin get_voltage_func 0 */

  /* add user code end get_voltage_func 0 */

  /* add user code begin get_voltage_func 2 */
  
  /* add user code end get_voltage_func 2 */

  /* Infinite loop */
  while(1)
  {
  /* add user code begin get_voltage_func 1 */
    vTaskDelay(1);
    /* add user code end get_voltage_func 1 */
  }
}


/**
  * @brief key_task function.
  * @param  none
  * @retval none
  */
void key_func(void *pvParameters)
{
  /* add user code begin key_func 0 */

  /* add user code end key_func 0 */

  /* add user code begin key_func 2 */

  /* add user code end key_func 2 */

  /* Infinite loop */
  while(1)
  {
  /* add user code begin key_func 1 */
    key_handle();
    vTaskDelay(KEY_TASK_TIME);
    /* add user code end key_func 1 */
  }
}


/**
  * @brief beep_task function.
  * @param  none
  * @retval none
  */
void beep_func(void *pvParameters)
{
  /* add user code begin beep_func 0 */

  /* add user code end beep_func 0 */

  /* add user code begin beep_func 2 */
   
  /* add user code end beep_func 2 */

  /* Infinite loop */
  while(1)
  {
  /* add user code begin beep_func 1 */
    beep_handle();
    vTaskDelay(BEEP_TASK_TIME);
    /* add user code end beep_func 1 */
  }
}


/**
  * @brief ina226_task function.
  * @param  none
  * @retval none
  */
void ina226_func(void *pvParameters)
{
  /* add user code begin ina226_func 0 */
  /* add user code end ina226_func 0 */

  /* add user code begin ina226_func 2 */
  i2c_config();
  INA226_Init(&ina226);
  /* add user code end ina226_func 2 */

  /* Infinite loop */
  while(1)
  {
  /* add user code begin ina226_func 1 */
    ina226_handle();
    vTaskDelay(INA226_HANDLE_TIME);
    /* add user code end ina226_func 1 */
  }
}


/**
  * @brief output_task function.
  * @param  none
  * @retval none
  */
void output_func(void *pvParameters)
{
  /* add user code begin output_func 0 */

  /* add user code end output_func 0 */

  /* add user code begin output_func 2 */

  /* add user code end output_func 2 */

  /* Infinite loop */
  while(1)
  {
  /* add user code begin output_func 1 */
    output_handle();
    vTaskDelay(OUTPUT_HANDLE_TIME);
    /* add user code end output_func 1 */
  }
}


/**
  * @brief iap_task function.
  * @param  none
  * @retval none
  */
void iap_func(void *pvParameters)
{
  /* add user code begin iap_func 0 */
  /* add user code end iap_func 0 */

  /* add user code begin iap_func 2 */
  iap_init();
  /* add user code end iap_func 2 */

  /* Infinite loop */
  while(1)
  {
  /* add user code begin iap_func 1 */
    iap_command_handle();
   
    vTaskDelay(IAP_TASK_TIME);
    /* add user code end iap_func 1 */
  }
}


/**
  * @brief wtd_task function.
  * @param  none
  * @retval none
  */
void wtd_func(void *pvParameters)
{
  /* add user code begin wtd_func 0 */
  /* add user code end wtd_func 0 */

  /* add user code begin wtd_func 2 */
  /* if enabled, please feed the dog through wdt_counter_reload() function */
  // wdt_enable();

  /* add user code end wtd_func 2 */

  /* Infinite loop */
  while(1)
  {
  /* add user code begin wtd_func 1 */
    // wdt_counter_reload();
    vTaskDelay(FEED_DOG_TASK_TIME);
    /* add user code end wtd_func 1 */
  }
}


/**
  * @brief lcd_task function.
  * @param  none
  * @retval none
  */
void lcd_func(void *pvParameters)
{
  /* add user code begin lcd_func 0 */
 
  lcd_init();
  lcd_clear(RED);
  arm_irq_safe
  {
        arm_2d_init();
        disp_adapter0_init();
  }
  
  arm_2d_scene_matrix_init(&DISP0_ADAPTER);
  arm_2d_scene_player_switch_to_next_scene(&DISP0_ADAPTER);
  /* add user code end lcd_func 0 */

  /* add user code begin lcd_func 2 */
 
  /* add user code end lcd_func 2 */

  /* Infinite loop */
  while(1)
  {
  /* add user code begin lcd_func 1 */
     //lcd_handle();
	 disp_adapter0_task();
     vTaskDelay(LCD_TASK_TIME);

  /* add user code end lcd_func 1 */
  }
}


/**
  * @brief test_task function.
  * @param  none
  * @retval none
  */
void test_func(void *pvParameters)
{
  /* add user code begin test_func 0 */

  /* add user code end test_func 0 */

  /* add user code begin test_func 2 */

  /* add user code end test_func 2 */

  /* Infinite loop */
  while(1)
  {
  /* add user code begin test_func 1 */
     test_handle();
     vTaskDelay(TEST_TASK_TIME);
  /* add user code end test_func 1 */
  }
}


/* add user code begin 2 */
void Disp0_DrawBitmap(uint32_t x, uint32_t y, uint32_t width, uint32_t height, const uint8_t *bitmap)
{
    lcd_show_internal_img(x, y, width, height, bitmap);
}

void __disp_adapter0_request_async_flushing(
    void *pTarget,
    bool bIsNewFrame,
    int16_t iX,
    int16_t iY,
    int16_t iWidth,
    int16_t iHeight,
    const uint16_t *pBuffer)
{
    lcd_show_internal_img_dma(iX, iY, iWidth, iHeight, (const uint8_t *)pBuffer);
}

/* add user code end 2 */

