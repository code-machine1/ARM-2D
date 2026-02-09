/**
 * @file lv_conf.h
 * Configuration file for v8.3.4 (Optimized for 224K SRAM / 1MB Flash, max refresh/performance)
 */

/* clang-format off */
#if 1 /*Set it to "1" to enable content*/

#ifndef LV_CONF_H
//#define LV_CONF_H

#include <stdint.h>
#include "RTE_Components.h"

/*====================
   COLOR SETTINGS
 *====================*/
/* 保持16位色深（平衡性能和显存占用，8位色偏色，32位占双倍内存） */
#define LV_COLOR_DEPTH 16
/* SPI屏建议开启（根据实际屏显接口调整，提升16位色传输速度） */
#define LV_COLOR_16_SWAP 1
/* 关闭透明屏（节省内存，非刚需则禁用） */
#define LV_COLOR_SCREEN_TRANSP 0
/* 简化颜色混合（减少CPU计算量） */
#define LV_COLOR_MIX_ROUND_OFS 0
/* 关闭色度键（非刚需则禁用） */
#define LV_COLOR_CHROMA_KEY lv_color_hex(0x00ff00)

/*=========================
   MEMORY SETTINGS (核心优化)
 *=========================*/
/* 使用LVGL内置内存分配（更可控，减少碎片） */
#define LV_MEM_CUSTOM 0
#if LV_MEM_CUSTOM == 0
    /* 内存池大小：分配80KB（224K SRAM中预留足够空间给其他程序，同时满足LVGL高性能） */
    #define LV_MEM_SIZE (80U * 1024U)          
    #define LV_MEM_ADR 0     /* 0: 自动分配，无需指定地址 */
#else
    #define LV_MEM_CUSTOM_INCLUDE <stdlib.h>
    #define LV_MEM_CUSTOM_ALLOC   malloc
    #define LV_MEM_CUSTOM_FREE    free
    #define LV_MEM_CUSTOM_REALLOC realloc
#endif

/* 增加渲染缓冲区数量（减少绘制阻塞，提升刷新率） */
#define LV_MEM_BUF_MAX_NUM 32
/* 启用标准memcpy/memset（硬件优化的库函数比LVGL自带更快） */
#define LV_MEMCPY_MEMSET_STD 1

/*====================
   HAL SETTINGS (刷新率核心)
 *====================*/
/* 降低默认刷新周期（从30ms→15ms，提升刷新率上限，需屏显驱动能跟上） */
#define LV_DISP_DEF_REFR_PERIOD 15      /*[ms]*/
/* 降低输入设备读取周期（非输入刚需可设更大，这里优先显示性能） */
#define LV_INDEV_DEF_READ_PERIOD 50     /*[ms]*/

/* 启用自定义tick（精准计时，避免手动调用lv_tick_inc，减少中断开销） */
#ifdef __PERF_COUNTER__
    #define LV_TICK_CUSTOM 1
    #if LV_TICK_CUSTOM
        extern uint32_t SystemCoreClock;
        #define LV_TICK_CUSTOM_INCLUDE          "perf_counter.h"
        #define LV_TICK_CUSTOM_SYS_TIME_EXPR    get_system_ms()
    #endif
#else
    #define LV_TICK_CUSTOM 0  /* 强制启用（根据实际系统调整头文件/表达式） */
    #define LV_TICK_CUSTOM_INCLUDE "Arduino.h"
    #define LV_TICK_CUSTOM_SYS_TIME_EXPR (millis())
#endif

/* DPI默认值（不影响性能，按需调整） */
#define LV_DPI_DEF 130

/*=======================
 * FEATURE CONFIGURATION (性能精简)
 *=======================*/
/* 关闭复杂绘制引擎（阴影/渐变/圆角等，极致性能优先，刚需则开） */
#define LV_DRAW_COMPLEX 0
#if LV_DRAW_COMPLEX != 0
    #define LV_SHADOW_CACHE_SIZE 0
    #define LV_CIRCLE_CACHE_SIZE 0
#endif

/* 精简图层缓冲区（无透明/渐变时，大幅减少内存占用） */
#define LV_LAYER_SIMPLE_BUF_SIZE          (8 * 1024)
#define LV_LAYER_SIMPLE_FALLBACK_BUF_SIZE (2 * 1024)

/* 关闭图片缓存（Flash仅1MB，无复杂图片解码则禁用） */
#define LV_IMG_CACHE_DEF_SIZE 0
/* 关闭渐变相关（精简内存/计算） */
#define LV_GRADIENT_MAX_STOPS 2
#define LV_GRAD_CACHE_DEF_SIZE 0
#define LV_DITHER_GRADIENT 0
/* 关闭旋转缓冲区（非旋转屏则禁用） */
#define LV_DISP_ROT_MAX_BUF 0

/*-------------
 * GPU (无则全关)
 *-----------*/
#define LV_USE_GPU_STM32_DMA2D 0
#define LV_USE_GPU_SWM341_DMA2D 0
#define LV_USE_GPU_NXP_PXP 0
#define LV_USE_GPU_SDL 0

/*-------------
 * Logging (关闭，减少开销)
 *-----------*/
#define LV_USE_LOG 0
#if LV_USE_LOG
    #define LV_LOG_LEVEL LV_LOG_LEVEL_NONE
    #define LV_LOG_PRINTF 0
#endif

/*-------------
 * Asserts (关闭，减少分支/开销，调试时可开)
 *-----------*/
#define LV_USE_ASSERT_NULL          0
#define LV_USE_ASSERT_MALLOC        0
#define LV_USE_ASSERT_STYLE         0
#define LV_USE_ASSERT_MEM_INTEGRITY 0
#define LV_USE_ASSERT_OBJ           0

/*-------------
 * 性能监控（保留，方便调试刷新率/FPS）
 *-----------*/
#define LV_USE_PERF_MONITOR 1
#if LV_USE_PERF_MONITOR
    #define LV_USE_PERF_MONITOR_POS LV_ALIGN_BOTTOM_RIGHT
#endif
#define LV_USE_MEM_MONITOR 0  /* 关闭内存监控（节省内存） */
#define LV_USE_REFR_DEBUG 0   /* 关闭重绘调试（减少开销） */

/* 精简字符串处理（减少Flash/内存） */
#define LV_SPRINTF_CUSTOM 1
#if LV_SPRINTF_CUSTOM
    #define LV_SPRINTF_INCLUDE <stdio.h>
    #define lv_snprintf  snprintf
    #define lv_vsnprintf vsnprintf
#else
    #define LV_SPRINTF_USE_FLOAT 0  /* 关闭浮点打印（节省Flash） */
#endif

#define LV_USE_USER_DATA 0  /* 无自定义数据则关闭 */
#define LV_ENABLE_GC 0      /* 关闭GC（非脚本绑定则禁用） */

/*=====================
 *  COMPILER SETTINGS
 *====================*/
#define LV_BIG_ENDIAN_SYSTEM 0
#define LV_ATTRIBUTE_MEM_ALIGN_SIZE 8  /* 按硬件优化对齐（提升访问速度） */
#define LV_ATTRIBUTE_MEM_ALIGN __attribute__((aligned(8)))
#define LV_USE_LARGE_COORD 0  /* 关闭大坐标（节省内存，坐标范围±32K足够） */

/*==================
 *   FONT USAGE (Flash精简核心)
 *===================*/
/* 只保留刚需字体（示例：仅12/14号Montserrat，其余全关） */
#define LV_FONT_MONTSERRAT_8  0
#define LV_FONT_MONTSERRAT_10 0
#define LV_FONT_MONTSERRAT_12 1
#define LV_FONT_MONTSERRAT_14 1
#define LV_FONT_MONTSERRAT_16 0
#define LV_FONT_MONTSERRAT_18 0
#define LV_FONT_MONTSERRAT_20 0
#define LV_FONT_MONTSERRAT_22 0
#define LV_FONT_MONTSERRAT_24 0
/* 以下超大字体全关 */
#define LV_FONT_MONTSERRAT_26 0
#define LV_FONT_MONTSERRAT_28 0
#define LV_FONT_MONTSERRAT_30 0
#define LV_FONT_MONTSERRAT_32 0
#define LV_FONT_MONTSERRAT_34 0
#define LV_FONT_MONTSERRAT_36 0
#define LV_FONT_MONTSERRAT_38 0
#define LV_FONT_MONTSERRAT_40 0
#define LV_FONT_MONTSERRAT_42 0
#define LV_FONT_MONTSERRAT_44 0
#define LV_FONT_MONTSERRAT_46 0
#define LV_FONT_MONTSERRAT_48 0

/* 关闭所有特殊字体（节省Flash） */
#define LV_FONT_MONTSERRAT_12_SUBPX      0
#define LV_FONT_MONTSERRAT_28_COMPRESSED 0
#define LV_FONT_DEJAVU_16_PERSIAN_HEBREW 0
#define LV_FONT_SIMSUN_16_CJK            0
#define LV_FONT_UNSCII_8  0
#define LV_FONT_UNSCII_16 0

/* 自定义字体声明（无则留空） */
#define LV_FONT_CUSTOM_DECLARE
/* 默认字体（选最小的刚需字体，减少内存） */
#define LV_FONT_DEFAULT &lv_font_montserrat_12

/* 关闭字体高级功能（节省Flash/内存） */
#define LV_FONT_FMT_TXT_LARGE 0
#define LV_USE_FONT_COMPRESSED 0
#define LV_USE_FONT_SUBPX 0
#define LV_USE_FONT_PLACEHOLDER 0

/*=================
 *  TEXT SETTINGS
 *=================*/
#define LV_TXT_ENC LV_TXT_ENC_ASCII  /* 仅ASCII（比UTF8快，刚需UTF8则改回） */
#define LV_TXT_BREAK_CHARS " ,.;:-_"
#define LV_TXT_LINE_BREAK_LONG_LEN 0  /* 关闭长文本换行优化（减少计算） */
#define LV_TXT_COLOR_CMD "#"
#define LV_USE_BIDI 0  /* 关闭双向文本（节省开销） */
#define LV_USE_ARABIC_PERSIAN_CHARS 0  /* 关闭阿拉伯/波斯文处理 */

/*==================
 *  WIDGET USAGE (仅保留刚需，其余全关)
 *==================*/
/* 示例：仅保留最基础控件，按需开启 */
#define LV_USE_ARC        0
#define LV_USE_BAR        1  /* 刚需则开 */
#define LV_USE_BTN        1  /* 刚需则开 */
#define LV_USE_BTNMATRIX  0
#define LV_USE_CANVAS     0
#define LV_USE_CHECKBOX   1  /* 刚需则开 */
#define LV_USE_DROPDOWN   0
#define LV_USE_IMG        0  /* 无图片则关 */
#define LV_USE_LABEL      1  /* 刚需则开 */
#if LV_USE_LABEL
    #define LV_LABEL_TEXT_SELECTION 0  /* 关闭文本选择 */
    #define LV_LABEL_LONG_TXT_HINT 0   /* 短文本则关（减少内存） */
#endif
#define LV_USE_LINE       1
#define LV_USE_ROLLER     0
#define LV_USE_SLIDER     0
#define LV_USE_SWITCH     1  /* 刚需则开 */
#define LV_USE_TEXTAREA   0
#define LV_USE_TABLE      0

/*==================
 * EXTRA COMPONENTS (全关，刚需再开)
 *==================*/
#define LV_USE_ANIMIMG    0
#define LV_USE_CALENDAR   0
#define LV_USE_CHART      0
#define LV_USE_COLORWHEEL 0
#define LV_USE_IMGBTN     0
#define LV_USE_KEYBOARD   0
#define LV_USE_LED        0
#define LV_USE_LIST       0
#define LV_USE_MENU       0
#define LV_USE_METER      0
#define LV_USE_MSGBOX     0
#define LV_USE_SPAN       0
#define LV_USE_SPINBOX    0
#define LV_USE_SPINNER    0
#define LV_USE_TABVIEW    0
#define LV_USE_TILEVIEW   0
#define LV_USE_WIN        0

/*-----------
 * Themes (仅保留刚需，减少Flash/内存)
 *----------*/
#ifdef RTE_GRAPHICS_LVGL_USE_EXTRA_THEMES
    #define LV_USE_THEME_DEFAULT 0  /* 关闭默认主题（自定义极简主题更省资源） */
    #define LV_USE_THEME_BASIC 1    /* 仅保留基础主题（最简） */
    #define LV_USE_THEME_MONO 0
#else
    #define LV_USE_THEME_DEFAULT    0
    #define LV_USE_THEME_BASIC      1
    #define LV_USE_THEME_MONO       0
#endif

/*-----------
 * Layouts (仅保留刚需)
 *----------*/
#define LV_USE_FLEX 1  /* Flex布局高效，刚需则开 */
#define LV_USE_GRID 0  /* 网格布局非刚需则关 */

/*-----------
 * Others (全关)
 *----------*/
#define LV_USE_SNAPSHOT 0
#define LV_USE_MONKEY 0
#define LV_USE_GRIDNAV 0
#define LV_USE_FRAGMENT 0
#define LV_USE_IMGFONT 0
#define LV_USE_MSG 0
#define LV_USE_IME_PINYIN 0

/*==================
* EXAMPLES (关闭，节省Flash)
*==================*/
#define LV_BUILD_EXAMPLES 0

/*--END OF LV_CONF_H--*/
#endif /*LV_CONF_H*/
#endif /*End of "Content enable"*/