#include <stdbool.h>
#include "key_handle.h"
#include "beep_handle.h"
#include "DI02.h"


#include "freertos_app.h"
KEY_DEFINE(key_1, GPIOC, GPIO_PINS_13, 0);
KEY_DEFINE(key_2, GPIOC, GPIO_PINS_14, 0);
KEY_DEFINE(key_3, GPIOB, GPIO_PINS_3, 0);
KEY_DEFINE(key_4, GPIOB, GPIO_PINS_4, 0);

#define KEY_COUNT 4

key_obj *keys[KEY_COUNT] = {&key_1, &key_2, &key_3, &key_4};
key_event_t key_event[KEY_COUNT];
static EVENT KEY_HANDLE_EVENT = END_EVENT;

static void get_event(void)
{
    static bool first_in = false;

    if (first_in == false)
    {
        first_in = true;
        key_set_scan_interval(KEY_TASK_TIME);
        key_set_timing_simple(&key_1, KEY_TASK_TIME, 800, 0, 0);
        key_set_timing_simple(&key_2, KEY_TASK_TIME, 800, 0, 0);
        key_set_timing_simple(&key_3, KEY_TASK_TIME, 800, 0, 0);
        key_set_timing_simple(&key_4, KEY_TASK_TIME, 800, 0, 0);
    }

    /* scan key begin */
    for (int i = 0; i < KEY_COUNT; i++)
    {
        key_event[i] = key_event_check(keys[i]);
    }

    /* scan key end */

    if (key_event[0] != KEY_NONE)
    {
        switch (key_event[0])
        {
        case KEY_SHORT_PRESS:
            /* switch test function */
		    KEY_HANDLE_EVENT = TEST_FUNCTION_SWITCH;
            sbeep.status = BEEP_SHORT;
            break;

        case KEY_LONG_PRESS:
            sbeep.status = BEEP_LONG;
            break;

        default:
            break;
        }
    }

    if (key_event[1] != KEY_NONE)
    {
        switch (key_event[1])
        {
        case KEY_SHORT_PRESS:
            /* switch page */
		    KEY_HANDLE_EVENT = PAGE_SWITCH;
            sbeep.status = BEEP_SHORT;
            break;

        case KEY_LONG_PRESS:
            sbeep.status = BEEP_LONG;
            break;

        default:
            break;
        }
    }

    if (key_event[2] != KEY_NONE)
    {
        switch (key_event[2])
        {
        case KEY_SHORT_PRESS:
            /* enable burn */
		   KEY_HANDLE_EVENT = DMA_OUTPUT_STATE;
            sbeep.status = BEEP_SHORT;
            break;

        case KEY_LONG_PRESS:
            sbeep.status = BEEP_LONG;
            break;

        default:
            break;
        }
    }

    if (key_event[3] != KEY_NONE)
    {
        switch (key_event[3])
        {
        case KEY_SHORT_PRESS:
            /* set dma output level */
            KEY_HANDLE_EVENT = DMA_OUTPUT_LEVEL_SWITCH;
            sbeep.status = BEEP_SHORT;
            break;

        case KEY_LONG_PRESS:
            sbeep.status = BEEP_LONG;
            break;

        default:
            break;
        }
    }
}



static void event_handle(void)
{
    static bool page = false;

    switch (KEY_HANDLE_EVENT)
    {
    case DMA_OUTPUT_LEVEL_SWITCH:
        if (sdi02.dma_output_state == DMA_OUTPUT_CLOSE &&
                sdi02.page == FUNCTION_PAGE)
        {
			sdi02.dma_output_level++;
            if (sdi02.dma_output_level > LEVEL_4)
            {
                sdi02.dma_output_level = LEVEL_1;
            }
 
        }
        KEY_HANDLE_EVENT = END_EVENT;
        break;

    case DMA_OUTPUT_STATE:
        if (sdi02.page == FUNCTION_PAGE)
        {
            if (sdi02.dma_output_state == DMA_OUTPUT_CLOSE)
            {
                sdi02.dma_output_state = DMA_OUTPUT_OPEN;
			    gpio_bits_set(GPIOA,GPIO_PINS_1);
            }
            else if (sdi02.dma_output_state == DMA_OUTPUT_OPEN)
            {
                sdi02.dma_output_state = DMA_OUTPUT_CLOSE;
				gpio_bits_reset(GPIOA,GPIO_PINS_1);
            }
        }

        KEY_HANDLE_EVENT = END_EVENT;
        break;

    case PAGE_SWITCH:
        sdi02.page++;

        if (sdi02.page > USB_TYPEC_PAGE)
        {
            sdi02.page = VALUE_PAGE;
        }

		if(sdi02.page!= FUNCTION_PAGE)
		{
		    sdi02.dma_output_state = DMA_OUTPUT_CLOSE;
			gpio_bits_reset(GPIOA,GPIO_PINS_1);
		}
		
		
        KEY_HANDLE_EVENT = END_EVENT;
        break;

    case TEST_FUNCTION_SWITCH:
        if (sdi02.page == FUNCTION_PAGE)
        {
            if (sdi02.test_function == TEST_DIODE)
            {
                sdi02.test_function = TEST_VOLTAGE;
            }
            else if (sdi02.test_function == TEST_VOLTAGE)
            {
                sdi02.test_function = TEST_DIODE;
            }
        }

        KEY_HANDLE_EVENT = END_EVENT;
        break;

    case END_EVENT:
        break;
    }
}

void key_handle(void)
{
    get_event();
    event_handle();
}
