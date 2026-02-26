/* add user code begin Header */
/**
  ******************************************************************************
  * File Name          : freertos_app.h
  * Description        : Code for freertos applications
  */
/* add user code end Header */
  
#ifndef FREERTOS_APP_H
#define FREERTOS_APP_H

/* Includes ------------------------------------------------------------------*/
#include "FreeRTOS.h"
#include "task.h"
#include "semphr.h"
#include "queue.h"
#include "timers.h"
#include "event_groups.h"

/* private includes -------------------------------------------------------------*/
/* add user code begin private includes */
#include "iap.h"
#include "PC_comm_handle.h"
#include "get_adc_voltage_handle.h"
#include "key_handle.h"
#include "beep_handle.h"
#include "ina226_handle.h"
#include "output_handle.h"
#include "lcd_handle.h"
#include "test_handle.h"
#include "perf_counter.h"

#include "arm_2d.h"
#include "arm_2d_disp_adapters.h"
#include "arm_2d_scene_matrix.h"
/* add user code end private includes */

/* exported types -------------------------------------------------------------*/
/* add user code begin exported types */

/* add user code end exported types */

/* exported constants --------------------------------------------------------*/
/* add user code begin exported constants */

/* add user code end exported constants */

/* exported macro ------------------------------------------------------------*/
/* add user code begin exported macro */

/* add user code end exported macro */

/* task handler */
extern TaskHandle_t pc_task_handle;
extern TaskHandle_t get_voltage_task_handle;
extern TaskHandle_t key_task_handle;
extern TaskHandle_t beep_task_handle;
extern TaskHandle_t ina226_task_handle;
extern TaskHandle_t output_task_handle;
extern TaskHandle_t iap_task_handle;
extern TaskHandle_t wtd_task_handle;
extern TaskHandle_t lcd_task_handle;
extern TaskHandle_t test_task_handle;
/* declaration for task function */
void pc_func(void *pvParameters);
void get_voltage_func(void *pvParameters);
void key_func(void *pvParameters);
void beep_func(void *pvParameters);
void ina226_func(void *pvParameters);
void output_func(void *pvParameters);
void iap_func(void *pvParameters);
void wtd_func(void *pvParameters);
void lcd_func(void *pvParameters);
void test_func(void *pvParameters);

/* queue handler */
extern QueueHandle_t adc_value_handle;
extern QueueHandle_t ina226_value_handle;

/* add user code begin 0 */
 
/* add user code end 0 */

void freertos_task_create(void);
void freertos_queue_create(void);
void wk_freertos_init(void);

/* add user code begin 1 */

/* add user code end 1 */

#endif /* FREERTOS_APP_H */
