#ifndef _KEY_HANDLE_H
#define _KEY_HANDLE_H
#include "key.h"
#define KEY_TASK_TIME 20

typedef enum
{
  DMA_OUTPUT_STATE,
  DMA_OUTPUT_LEVEL_SWITCH,
  PAGE_SWITCH,
  TEST_FUNCTION_SWITCH,
  END_EVENT,

} EVENT;

void key_handle(void);
#endif
