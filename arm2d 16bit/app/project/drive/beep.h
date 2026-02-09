#ifndef _BEEP_H
#define _BEEP_H

#include <stdio.h>
#include "at32f403a_407.h"

/* output */
#define BEEP_PORT             GPIOA
#define BEEP_PIN              GPIO_PINS_2
#define BEEP_TMR              TMR9
#define BEEP_TMR_CHANNEL      TMR_SELECT_CHANNEL_1
typedef enum
{
    BEEP_OPEN = 0,
    BEEP_CLOSE,
} BEEP_WORK;

typedef enum
{
    BEEP_OFF = 0,
    BEEP_SHORT,         // 短鸣一声
    BEEP_LONG,          // 长鸣一声  
    BEEP_FAST_BEEP,     // 急促短鸣（连续快速）
    BEEP_SLOW_BEEP,     // 缓慢长鸣（连续缓慢）
    BEEP_SIREN,         // 警笛声
    BEEP_AMBULANCE,     // 救护车声
    BEEP_CONFIRM,       // 确认声
    BEEP_ERROR,         // 错误声
    BEEP_ALWAYS,        // 一直响（新增）
    
} BEEP_STATUS;

typedef struct
{
    BEEP_WORK beep_work;
    char *name;
    BEEP_STATUS status;
    
    // 内部状态机变量
    uint16_t counter;
    uint16_t cycle_count;
    uint8_t phase;
    uint16_t current_freq;
    
} beep_t;

// 全局蜂鸣器实例
extern beep_t sbeep;

// 蜂鸣器处理函数（在中断中调用）
void BeepProc(beep_t *beep);

// 设置蜂鸣器状态
void BeepSetStatus(BEEP_STATUS status);

#endif