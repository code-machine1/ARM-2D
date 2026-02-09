#include "lcd_handle.h"
#include <math.h>
#include <string.h>
#include <stdio.h>

/* ============================
   COLOR DEFINITIONS
============================ */

#define LCD_COLOR_ORANGE          0xfc40     // Orange
#define LCD_COLOR_DARK_BLUE       0x043F     // Dark Blue
#define LCD_COLOR_DARK_GRAY       0x18c3     // Dark Gray
#define LCD_COLOR_WHITE           WHITE      // White
#define LCD_COLOR_GREEN           0x07E0     // Green
#define LCD_COLOR_RED             0xF800     // Red
#define LCD_COLOR_BLACK           BLACK      // Black
#define LCD_COLOR_LIGHT_ORANGE    0xFD20     // Light Orange
#define LCD_COLOR_MID_GRAY        0x3186     // Medium Gray


/* ============================
   CURVE PAGE CONFIGURATION
============================ */

/* Curve display speed */
#define GLOBAL_UPDATE_INTERVAL_MS 50     // 50ms = 20fps
#define LOCAL_SPEED_MULTIPLIER 2         // Reduce x-axis point density for faster display

/* Chart region boundaries */
#define CURVE_CHART_X1               45
#define CURVE_CHART_Y1               34
#define CURVE_CHART_X2               435
#define CURVE_CHART_Y2               264
#define CURVE_CHART_WIDTH            (CURVE_CHART_X2 - CURVE_CHART_X1)   // 390
#define CURVE_CHART_HEIGHT           (CURVE_CHART_Y2 - CURVE_CHART_Y1)   // 230

/* Protected drawing region (inside border) */
#define CURVE_BORDER_WIDTH           1
#define CURVE_PROTECTED_X1           (CURVE_CHART_X1 + CURVE_BORDER_WIDTH)
#define CURVE_PROTECTED_Y1           (CURVE_CHART_Y1 + CURVE_BORDER_WIDTH)
#define CURVE_PROTECTED_X2           (CURVE_CHART_X2 - CURVE_BORDER_WIDTH)
#define CURVE_PROTECTED_Y2           (CURVE_CHART_Y2 - CURVE_BORDER_WIDTH)
#define CURVE_PROTECTED_WIDTH        (CURVE_CHART_WIDTH - 2 * CURVE_BORDER_WIDTH)
#define CURVE_PROTECTED_HEIGHT       (CURVE_CHART_HEIGHT - 2 * CURVE_BORDER_WIDTH)

/* Data buffer size */
#define CURVE_MAX_DATA_POINTS        (CURVE_CHART_WIDTH / LOCAL_SPEED_MULTIPLIER)

/* Numeric value display update rate */
#define CURVE_VALUE_DISPLAY_UPDATE_INTERVAL_MS 100

/* Scale label font */
#define CURVE_SCALE_FONT             FONT_12X6

/* Current/Voltage value display font */
#define CURVE_VALUE_DISPLAY_FONT     FONT_24X12
#define CURVE_VALUE_FONT_WIDTH       12
#define CURVE_VALUE_FONT_HEIGHT      24

/* Voltage display position (left side) */
#define CURVE_VOLTAGE_DISPLAY_X      (CURVE_CHART_X1 + 110)
#define CURVE_VOLTAGE_DISPLAY_Y      (CURVE_CHART_Y2 + 15)
#define CURVE_VOLTAGE_MAX_CHARS      7      // Max characters (e.g., "xx.xxV")
#define CURVE_VOLTAGE_DISPLAY_WIDTH  (CURVE_VOLTAGE_MAX_CHARS * CURVE_VALUE_FONT_WIDTH + 2)
#define CURVE_VOLTAGE_DISPLAY_HEIGHT (CURVE_VALUE_FONT_HEIGHT + 2)
#define CURVE_VOLTAGE_TEXT_COLOR     LCD_COLOR_ORANGE
#define CURVE_VOLTAGE_BG_COLOR       LCD_COLOR_MID_GRAY

/* Voltage precision threshold */
#define VOLTAGE_PRECISION_THRESHOLD  10.0f

/* Current display position (right side) */
#define CURVE_CURRENT_DISPLAY_X      (CURVE_CHART_X2 - 90)
#define CURVE_CURRENT_DISPLAY_Y      (CURVE_CHART_Y2 + 15)
#define CURVE_CURRENT_MAX_CHARS      7      // Max characters (e.g., "XXX.XmA" or "X.XXXA")
#define CURVE_CURRENT_DISPLAY_WIDTH  (CURVE_CURRENT_MAX_CHARS * CURVE_VALUE_FONT_WIDTH + 2)
#define CURVE_CURRENT_DISPLAY_HEIGHT (CURVE_VALUE_FONT_HEIGHT + 2)
#define CURVE_CURRENT_TEXT_COLOR     LCD_COLOR_DARK_BLUE
#define CURVE_CURRENT_BG_COLOR       LCD_COLOR_MID_GRAY


/* ============================
   VALUE PAGE CONFIGURATION
============================ */

/* Value page update rate */
#define VALUE_PAGE_UPDATE_INTERVAL_MS 200

/* Font definitions */
#define VALUE_PAGE_MAIN_FONT      FONT_40X20    // Numeric value font
#define VALUE_PAGE_UNIT_FONT      FONT_24X12    // Unit font

/* Font dimensions */
#define VALUE_PAGE_MAIN_FONT_WIDTH    20    // Numeric font width
#define VALUE_PAGE_MAIN_FONT_HEIGHT   40    // Numeric font height
#define VALUE_PAGE_UNIT_FONT_WIDTH    12    // Unit font width
#define VALUE_PAGE_UNIT_FONT_HEIGHT   24    // Unit font height

/* Voltage display position */
#define VALUE_PAGE_VOLTAGE_X          80
#define VALUE_PAGE_VOLTAGE_Y          200
#define VALUE_PAGE_VOLTAGE_UNIT_X     (VALUE_PAGE_VOLTAGE_X + 40)
#define VALUE_PAGE_VOLTAGE_UNIT_Y     (VALUE_PAGE_VOLTAGE_Y + 60)
#define VALUE_PAGE_VOLTAGE_UNIT       "V"
#define VALUE_PAGE_VOLTAGE_TEXT_COLOR LCD_COLOR_LIGHT_ORANGE
#define VALUE_PAGE_VOLTAGE_BG_COLOR   0x3186
#define VALUE_PAGE_VOLTAGE_MAX_CHARS  10

/* Current display position */
#define VALUE_PAGE_CURRENT_X          310
#define VALUE_PAGE_CURRENT_Y          200
#define VALUE_PAGE_CURRENT_UNIT_X     (VALUE_PAGE_CURRENT_X + 30)
#define VALUE_PAGE_CURRENT_UNIT_Y     (VALUE_PAGE_CURRENT_Y + 60)
#define VALUE_PAGE_CURRENT_TEXT_COLOR LCD_COLOR_DARK_BLUE
#define VALUE_PAGE_CURRENT_BG_COLOR   0x3186
#define VALUE_PAGE_CURRENT_MAX_CHARS  5

/* Power display position */
#define VALUE_PAGE_POWER_X            230
#define VALUE_PAGE_POWER_Y            65
#define VALUE_PAGE_POWER_UNIT_X       (VALUE_PAGE_POWER_X + 120)
#define VALUE_PAGE_POWER_UNIT_Y       (VALUE_PAGE_POWER_Y + 10)
#define VALUE_PAGE_POWER_TEXT_COLOR   LCD_COLOR_GREEN
#define VALUE_PAGE_POWER_BG_COLOR     0x3186
#define VALUE_PAGE_POWER_MAX_CHARS    10

/* ============================
   FUNCTION PAGE CONFIGURATION
============================ */

/* Function page update rate */
#define FUNCTION_PAGE_UPDATE_INTERVAL_MS 200  // 功能页刷新速度控制，200ms

/* Function page icons */
#define FUNCTION_ICON_WIDTH     169
#define FUNCTION_ICON_HEIGHT    48

/* Icon display position (centered) */
#define FUNCTION_ICON_X         30
#define FUNCTION_ICON_Y         70

/* DMA输出状态图标位置 */
#define DMA_STATE_OPEN_X1       410    // OPEN图标位置1 X坐标
#define DMA_STATE_OPEN_Y1       210    // OPEN图标位置1 Y坐标
#define DMA_STATE_CLOSE_X2      410    // CLOSE图标位置2 X坐标
#define DMA_STATE_CLOSE_Y2      255    // CLOSE图标位置2 Y坐标
#define DMA_STATE_ICON_WIDTH    15     // 图标宽度
#define DMA_STATE_ICON_HEIGHT   15     // 图标高度

/* 固定电流值显示位置 */
#define DMA_CURRENT_X           200    // 电流值显示X坐标
#define DMA_CURRENT_Y           255    // 电流值显示Y坐标
#define DMA_CURRENT_TEXT_COLOR  LCD_COLOR_GREEN  // 电流值颜色
#define DMA_CURRENT_BG_COLOR    0x3186  // 电流值背景颜色
#define DMA_CURRENT_FONT        FONT_24X12      // 电流值字体
#define DMA_CURRENT_FONT_WIDTH  12     // 字体宽度
#define DMA_CURRENT_FONT_HEIGHT 24     // 字体高度

/* DMA输出电压值显示位置 */
#define DMA_VOLTAGE_X           200    // 电压值显示X坐标
#define DMA_VOLTAGE_Y           210    // 电压值显示Y坐标
#define DMA_VOLTAGE_TEXT_COLOR  LCD_COLOR_RED  // 电压值颜色
#define DMA_VOLTAGE_BG_COLOR    0x3186  // 电压值背景颜色
#define DMA_VOLTAGE_FONT        FONT_24X12      // 电压值字体
#define DMA_VOLTAGE_FONT_WIDTH  12     // 字体宽度
#define DMA_VOLTAGE_FONT_HEIGHT 24     // 字体高度

/* 电压值显示位置（原有的二极管/电压测试显示） */
#define FUNCTION_VOLTAGE_X      300
#define FUNCTION_VOLTAGE_Y      75
#define FUNCTION_VOLTAGE_TEXT_COLOR LCD_COLOR_LIGHT_ORANGE
#define FUNCTION_VOLTAGE_BG_COLOR   0x3186
#define FUNCTION_VOLTAGE_FONT   FONT_40X20
#define FUNCTION_VOLTAGE_FONT_WIDTH   20
#define FUNCTION_VOLTAGE_FONT_HEIGHT  40
#define FUNCTION_VOLTAGE_MAX_CHARS    7  // Max: "xx.xxV" or "x.xxxV"



/* ============================
   USB TYPE-C PAGE CONFIGURATION
============================ */

/* USB Type-C page update rate */
#define USB_TYPEC_UPDATE_INTERVAL_MS 200  // USB Type-C页刷新速度控制，200ms

/* 字体配置 */
#define USB_TYPEC_FONT           FONT_16X8  // 字体大小
#define USB_TYPEC_FONT_WIDTH     8          // 字体宽度
#define USB_TYPEC_FONT_HEIGHT    16          // 字体高度

/* 颜色配置 */
#define USB_TYPEC_VALUE_COLOR    LCD_COLOR_GREEN    // 激活状态数值颜色
#define USB_TYPEC_VALUE_COLOR_INACTIVE WHITE  // 非激活状态数值颜色
#define USB_TYPEC_BG_COLOR       0x3186    // 背景颜色

/* 显示项的宽度和高度（用于清除区域） */
#define USB_VALUE_WIDTH         80
#define USB_VALUE_HEIGHT        16

/* 上半部分：Type-C端口信息显示位置 */
/* 第一行 */
#define TYPEC_VTG_X     80
#define TYPEC_VTG_Y     90
#define TYPEC_DM_X      83
#define TYPEC_DM_Y      122
#define TYPEC_CC1_X     90
#define TYPEC_CC1_Y     156

#define TYPEC_CURRENT_X 270
#define TYPEC_CURRENT_Y 90
#define TYPEC_DP_X      285
#define TYPEC_DP_Y      122
#define TYPEC_CC2_X     295
#define TYPEC_CC2_Y     156

/* 下半部分：USB端口信息显示位置 */

#define USB_VTG_X       80
#define USB_VTG_Y       243
#define USB_DM_X        83
#define USB_DM_Y        275


#define USB_CURRENT_X   270
#define USB_CURRENT_Y   243
#define USB_DP_X        285
#define USB_DP_Y        275


/* ============================
   DEBUG CONFIGURATION
============================ */

/* Debug information display */
#define ENABLE_DEBUG_INFO 0 // 1: Enable debug info, 0: Disable

#if ENABLE_DEBUG_INFO
#define DEBUG_INFO_START_Y           (CURVE_CHART_Y1 + 10)
#define DEBUG_FPS_X                  (CURVE_CHART_X1 + 120)
#define DEBUG_FPS_Y                  (DEBUG_INFO_START_Y)
#define DEBUG_CPU_X                  (CURVE_CHART_X1 + 160)
#define DEBUG_CPU_Y                  (DEBUG_INFO_START_Y)
#define DEBUG_VOLTAGE_INFO_X         (CURVE_CHART_X1 + 5)
#define DEBUG_VOLTAGE_INFO_Y         (CURVE_CHART_Y1 + 5)
#define DEBUG_VOLTAGE_INFO_WIDTH     100
#define DEBUG_VOLTAGE_INFO_HEIGHT    30
#define DEBUG_CURRENT_INFO_X         (CURVE_CHART_X2 - 105)
#define DEBUG_CURRENT_INFO_Y         (CURVE_CHART_Y1 + 5)
#define DEBUG_CURRENT_INFO_WIDTH     100
#define DEBUG_CURRENT_INFO_HEIGHT    30
#endif


/* ============================
   VOLTAGE RANGE CONFIGURATION
============================ */

/**
 * Voltage range structure
 */
typedef struct
{
    float max_v;   // Maximum voltage (V)
    float min_v;   // Minimum voltage (V)
    float step_v;  // Scale step (V)
    char name[16]; // Range name
} voltage_range_t;

/**
 * Voltage range table (ascending order for auto-ranging)
 */
static const voltage_range_t g_voltage_ranges[] =
{
    {5.4f, 0.0f, 0.6f, "0-5.4V"},   // 5.4/9=0.6
    {9.0f, 0.0f, 1.0f, "0-9V"},     // 9/9=1.0
    {10.8f, 0.0f, 1.2f, "0-10.8V"}, // 10.8/9=1.2
    {18.0f, 0.0f, 2.0f, "0-18V"},   // 18/9=2.0
    {36.0f, 0.0f, 4.0f, "0-36V"}    // 36/9=4.0
};

#define VOLTAGE_RANGES_COUNT (sizeof(g_voltage_ranges) / sizeof(g_voltage_ranges[0]))
#define DEFAULT_VOLTAGE_RANGE_INDEX 0 // Default: 0-5.4V range


/* ============================
   CURRENT RANGE CONFIGURATION
============================ */

/**
 * Current range structure
 */
typedef struct
{
    float max_a;   // Maximum current (mA)
    float min_a;   // Minimum current (mA)
    float step_a;  // Scale step (mA)
    char name[16]; // Range name
} current_range_t;

/**
 * Current range table (generated by step rules)
 */
static const current_range_t g_current_ranges[] =
{
    {9.0f, 0.0f, 1.0f, "0-9mA"},   // Step 1mA
    {18.0f, 0.0f, 2.0f, "0-18mA"}, // Step 2mA
    {27.0f, 0.0f, 3.0f, "0-27mA"}, // Step 3mA
    {36.0f, 0.0f, 4.0f, "0-36mA"}, // Step 4mA
    {45.0f, 0.0f, 5.0f, "0-45mA"}, // Step 5mA
    {54.0f, 0.0f, 6.0f, "0-54mA"}, // Step 6mA
    {63.0f, 0.0f, 7.0f, "0-63mA"}, // Step 7mA
    {72.0f, 0.0f, 8.0f, "0-72mA"}, // Step 8mA
    {81.0f, 0.0f, 9.0f, "0-81mA"}, // Step 9mA

    {90.0f, 0.0f, 10.0f, "0-90mA"},   // Step 10mA
    {180.0f, 0.0f, 20.0f, "0-180mA"}, // Step 20mA
    {270.0f, 0.0f, 30.0f, "0-270mA"}, // Step 30mA
    {360.0f, 0.0f, 40.0f, "0-360mA"}, // Step 40mA
    {450.0f, 0.0f, 50.0f, "0-450mA"}, // Step 50mA
    {540.0f, 0.0f, 60.0f, "0-540mA"}, // Step 60mA
    {630.0f, 0.0f, 70.0f, "0-630mA"}, // Step 70mA
    {720.0f, 0.0f, 80.0f, "0-720mA"}, // Step 80mA
    {810.0f, 0.0f, 90.0f, "0-810mA"}, // Step 90mA

    {900.0f, 0.0f, 100.0f, "0-900mA"}, // Step 100mA
    {1800.0f, 0.0f, 200.0f, "0-1.8A"}, // Step 200mA
    {2700.0f, 0.0f, 300.0f, "0-2.7A"}, // Step 300mA
    {3600.0f, 0.0f, 400.0f, "0-3.6A"}, // Step 400mA
    {4500.0f, 0.0f, 500.0f, "0-4.5A"}, // Step 500mA
    {5400.0f, 0.0f, 600.0f, "0-5.4A"}, // Step 600mA
    {6300.0f, 0.0f, 700.0f, "0-6.3A"}, // Step 700mA
    {7200.0f, 0.0f, 800.0f, "0-7.2A"}, // Step 800mA
    {8100.0f, 0.0f, 900.0f, "0-8.1A"}  // Step 900mA, max 8.1A
};

#define CURRENT_RANGES_COUNT (sizeof(g_current_ranges) / sizeof(g_current_ranges[0]))
#define DEFAULT_CURRENT_RANGE_INDEX 0 // Default: 0-45mA range (5mA step)


/* ============================
   DATA STRUCTURES
============================ */

/**
 * Voltage chart data buffer
 */
typedef struct
{
    float voltage_buffer[CURVE_MAX_DATA_POINTS];
    uint16_t write_index;
    uint32_t last_update_time;
    uint8_t initialized;

    // Auto-ranging related
    uint8_t current_range;
    uint8_t pending_range;        // Pending range to switch to
    uint8_t range_change_pending; // Range change pending flag
} voltage_chart_t;

/**
 * Current chart data buffer
 */
typedef struct
{
    float current_buffer[CURVE_MAX_DATA_POINTS]; // Current data (mA)
    uint16_t write_index;
    uint32_t last_update_time;
    uint8_t initialized;

    // Auto-ranging related
    uint8_t current_range;
    uint8_t pending_range;        // Pending range to switch to
    uint8_t range_change_pending; // Range change pending flag
} current_chart_t;

/**
 * Performance statistics structure
 */
typedef struct
{
    uint32_t frame_count;
    uint32_t last_fps_time;
    float current_fps;
    float cpu_usage;
    uint32_t last_cpu_time;
    uint32_t idle_counter;
} perf_stats_t;

/**
 * Curve drawing cache structure
 */
typedef struct
{
    uint16_t prev_y_buffer[CURVE_MAX_DATA_POINTS]; // Previous Y coordinates for each point
    uint8_t prev_valid[CURVE_MAX_DATA_POINTS];     // Validity of each point in previous frame
    uint8_t initialized;
} curve_cache_t;


/* ============================
   GLOBAL VARIABLES
============================ */

static voltage_chart_t g_voltage_chart = {0};
static current_chart_t g_current_chart = {0};
static perf_stats_t g_perf = {0};
static curve_cache_t g_voltage_curve_cache = {0};
static curve_cache_t g_current_curve_cache = {0};
static float g_current_voltage = 0.0f; // Current voltage value (V)
static float g_current_current = 0.0f; // Current current value (mA)
static float g_current_power = 0.0f;   // Current power value (mW)

static bool g_page_changed = false;    // page change flag
static bool g_function_page_need_refresh = false;  // 新增：功能页需要立即刷新标志
static bool g_usb_typec_page_need_refresh = false;  // USB Type-C页需要立即刷新标志
 

/* ============================
   FUNCTION DECLARATIONS - CURVE PAGE
============================ */

// Curve page initialization
static void init_voltage_chart(void);
static void init_current_chart(void);

// Curve data updates
static void update_voltage_chart(float new_voltage);
static void update_current_chart(float new_current);

// Curve drawing functions
static void draw_chart_background(void);
static void draw_voltage_curve_optimized(void);
static void draw_current_curve_optimized(void);
static void draw_voltage_scale(void);
static void draw_current_scale(void);
static void draw_line_fast(int16_t x1, int16_t y1, int16_t x2, int16_t y2, uint16_t color);
static void draw_point_safe(int16_t x, int16_t y, uint16_t color);

// Coordinate conversion
static uint16_t voltage_to_y(float voltage, uint8_t range_index);
static uint16_t current_to_y(float current, uint8_t range_index);
static inline uint16_t voltage_to_current_y(float voltage);
static inline uint16_t current_to_current_y(float current);

// Auto-ranging functions
static void check_voltage_range_change(float new_voltage);
static void check_current_range_change(float new_current);
static void apply_voltage_range_change(void);
static void apply_current_range_change(void);
static float get_voltage_buffer_max(void);
static float get_current_buffer_max(void);

// Value display functions (curve page)
static void display_voltage_value_fast(float voltage);
static void display_current_value_fast(float current);
static void format_voltage_string(float voltage, char *buffer, size_t buffer_size);
static void format_current_string(float current, char *buffer, size_t buffer_size);

// Curve page main function
static void show_ina226_curve(void);


/* ============================
   FUNCTION DECLARATIONS - VALUE PAGE
============================ */

// Value page main functions
static void show_value_page(void);
static void update_value_page(float voltage, float current, float power);

// Value display functions (value page)
static void display_voltage_value_on_page(float voltage);
static void display_current_value_on_page(float current);
static void display_power_value_on_page(float power_mw);





/* ============================
   FUNCTION DECLARATIONS - DEBUG
============================ */

#if ENABLE_DEBUG_INFO
static void draw_voltage_info(void);
static void draw_current_info(void);
static void draw_info_display(void);
static void clear_info_area(void);
#endif

// Performance monitoring
static void init_perf_stats(void);
static void update_perf_stats(void);


/* ============================
   FUNCTION DECLARATIONS - UTILITIES
============================ */

static void show_page(void);
void lcd_handle(void);


/* ============================
   UTILITY FUNCTIONS
============================ */

/**
 * @brief Safe point drawing - protects border from overwriting
 * @param x X coordinate
 * @param y Y coordinate
 * @param color Color value
 */
static void draw_point_safe(int16_t x, int16_t y, uint16_t color)
{
    // Ensure not drawing on border
    if (x >= CURVE_PROTECTED_X1 && x <= CURVE_PROTECTED_X2 &&
            y >= CURVE_PROTECTED_Y1 && y <= CURVE_PROTECTED_Y2)
    {
        lcd_draw_point(x, y, color);
    }
}

/**
 * @brief Convert voltage value to Y coordinate (specified range)
 * @param voltage Voltage value (V)
 * @param range_index Range index
 * @return Y coordinate
 */
static uint16_t voltage_to_y(float voltage, uint8_t range_index)
{
    if (range_index >= VOLTAGE_RANGES_COUNT)
    {
        range_index = VOLTAGE_RANGES_COUNT - 1;
    }

    const voltage_range_t *range = &g_voltage_ranges[range_index];
    float voltage_range = range->max_v - range->min_v;

    if (voltage_range < 0.01f)
    {
        voltage_range = 0.01f;
    }

    // Limit voltage range
    if (voltage < range->min_v)
    {
        voltage = range->min_v;
    }

    if (voltage > range->max_v)
    {
        voltage = range->max_v;
    }

    // Calculate position in chart
    float ratio = (voltage - range->min_v) / voltage_range;
    uint16_t y = CURVE_PROTECTED_Y2 - (uint16_t)(ratio * CURVE_PROTECTED_HEIGHT);

    // Ensure within valid range
    if (y < CURVE_PROTECTED_Y1)
    {
        y = CURVE_PROTECTED_Y1;
    }

    if (y > CURVE_PROTECTED_Y2)
    {
        y = CURVE_PROTECTED_Y2;
    }

    return y;
}

/**
 * @brief Convert current value to Y coordinate (specified range)
 * @param current Current value (mA)
 * @param range_index Range index
 * @return Y coordinate
 */
static uint16_t current_to_y(float current, uint8_t range_index)
{
    if (range_index >= CURRENT_RANGES_COUNT)
    {
        range_index = CURRENT_RANGES_COUNT - 1;
    }

    const current_range_t *range = &g_current_ranges[range_index];
    float current_range = range->max_a - range->min_a;

    if (current_range < 0.01f)
    {
        current_range = 0.01f;
    }

    // Limit current range
    if (current < range->min_a)
    {
        current = range->min_a;
    }

    if (current > range->max_a)
    {
        current = range->max_a;
    }

    // Calculate position in chart
    float ratio = (current - range->min_a) / current_range;
    uint16_t y = CURVE_PROTECTED_Y2 - (uint16_t)(ratio * CURVE_PROTECTED_HEIGHT);

    // Ensure within valid range
    if (y < CURVE_PROTECTED_Y1)
    {
        y = CURVE_PROTECTED_Y1;
    }

    if (y > CURVE_PROTECTED_Y2)
    {
        y = CURVE_PROTECTED_Y2;
    }

    return y;
}

/**
 * @brief Convert voltage value to Y coordinate (using current range) - inline for efficiency
 * @param voltage Voltage value (V)
 * @return Y coordinate
 */
static inline uint16_t voltage_to_current_y(float voltage)
{
    return voltage_to_y(voltage, g_voltage_chart.current_range);
}

/**
 * @brief Convert current value to Y coordinate (using current range) - inline for efficiency
 * @param current Current value (mA)
 * @return Y coordinate
 */
static inline uint16_t current_to_current_y(float current)
{
    return current_to_y(current, g_current_chart.current_range);
}

/**
 * @brief Optimized fast line drawing - restores waveform accuracy
 * @param x1 Start X coordinate
 * @param y1 Start Y coordinate
 * @param x2 End X coordinate
 * @param y2 End Y coordinate
 * @param color Color value
 */
static void draw_line_fast(int16_t x1, int16_t y1, int16_t x2, int16_t y2, uint16_t color)
{
    // Fast rejection: skip lines completely outside protected area
    if ((x1 < CURVE_PROTECTED_X1 && x2 < CURVE_PROTECTED_X1) ||
            (x1 > CURVE_PROTECTED_X2 && x2 > CURVE_PROTECTED_X2) ||
            (y1 < CURVE_PROTECTED_Y1 && y2 < CURVE_PROTECTED_Y1) ||
            (y1 > CURVE_PROTECTED_Y2 && y2 > CURVE_PROTECTED_Y2))
    {
        return;
    }

    int16_t dx = abs(x2 - x1);
    int16_t dy = abs(y2 - y1);
    int16_t sx = (x1 < x2) ? 1 : -1;
    int16_t sy = (y1 < y2) ? 1 : -1;
    int16_t err = dx - dy;
    // Determine if line is mainly horizontal or vertical
    int16_t is_mainly_horizontal = (dx > dy);

    // Optimized drawing for mainly horizontal lines
    if (is_mainly_horizontal)
    {
        // Ensure drawing from left to right
        if (x1 > x2)
        {
            int16_t temp = x1;
            x1 = x2;
            x2 = temp;
            temp = y1;
            y1 = y2;
            y2 = temp;
            sx = 1;
            sy = (y1 < y2) ? 1 : -1;
            dx = x2 - x1;
            dy = abs(y2 - y1);
            err = dx - dy;
        }

        // Pre-calculate boundary values
        const int16_t min_x = CURVE_PROTECTED_X1;
        const int16_t max_x = CURVE_PROTECTED_X2;
        const int16_t min_y = CURVE_PROTECTED_Y1;
        const int16_t max_y = CURVE_PROTECTED_Y2;
        int16_t x = x1;
        int16_t y = y1;
        int16_t e2;

        while (x <= x2)
        {
            // Only draw within protected chart area
            if (x >= min_x && x <= max_x && y >= min_y && y <= max_y)
            {
                lcd_draw_point(x, y, color);
            }

            if (x == x2 && y == y2)
            {
                break;
            }

            e2 = 2 * err;

            if (e2 > -dy)
            {
                err -= dy;
                x += sx;
            }

            if (e2 < dx)
            {
                err += dx;
                y += sy;
            }
        }
    }
    else
    {
        // Mainly vertical lines, ensure drawing from top to bottom
        if (y1 > y2)
        {
            int16_t temp = x1;
            x1 = x2;
            x2 = temp;
            temp = y1;
            y1 = y2;
            y2 = temp;
            sx = (x1 < x2) ? 1 : -1;
            sy = 1;
            dx = abs(x2 - x1);
            dy = y2 - y1;
            err = dx - dy;
        }

        // Pre-calculate boundary values
        const int16_t min_x = CURVE_PROTECTED_X1;
        const int16_t max_x = CURVE_PROTECTED_X2;
        const int16_t min_y = CURVE_PROTECTED_Y1;
        const int16_t max_y = CURVE_PROTECTED_Y2;
        int16_t x = x1;
        int16_t y = y1;
        int16_t e2;

        while (y <= y2)
        {
            // Only draw within protected chart area
            if (x >= min_x && x <= max_x && y >= min_y && y <= max_y)
            {
                lcd_draw_point(x, y, color);
            }

            if (x == x2 && y == y2)
            {
                break;
            }

            e2 = 2 * err;

            if (e2 > -dy)
            {
                err -= dy;
                x += sx;
            }

            if (e2 < dx)
            {
                err += dx;
                y += sy;
            }
        }
    }
}

/**
 * @brief Format voltage string with appropriate precision based on voltage value
 * @param voltage Voltage value (V)
 * @param buffer Output buffer
 * @param buffer_size Buffer size
 */
static void format_voltage_string(float voltage, char *buffer, size_t buffer_size)
{
    if (voltage < VOLTAGE_PRECISION_THRESHOLD)
    {
        // Below 10V: show two decimal places
        snprintf(buffer, buffer_size, "%.2f", voltage);
    }
    else
    {
        // 10V and above: show one decimal place
        snprintf(buffer, buffer_size, "%.1f", voltage);
    }
}

/**
 * @brief Format current string with appropriate precision based on current value
 * @param current Current value (mA)
 * @param buffer Output buffer
 * @param buffer_size Buffer size
 */
static void format_current_string(float current, char *buffer, size_t buffer_size)
{
    if (current < 1.0f)
    {
        // Less than 1mA: show two decimal places
        snprintf(buffer, buffer_size, "%.2f", current);
    }
    else if (current < 10.0f)
    {
        // 1-10mA: show one decimal place
        snprintf(buffer, buffer_size, "%.1f", current);
    }
    else if (current < 1000.0f)
    {
        // 10mA-1A: show integer (mA unit)
        snprintf(buffer, buffer_size, "%.0f", current);
    }
    else
    {
        // Above 1A: show one decimal place (A unit)
        snprintf(buffer, buffer_size, "%.1f", current / 1000.0f);
    }
}

/**
 * @brief Get maximum voltage value from buffer
 * @return Maximum voltage value (V)
 */
static float get_voltage_buffer_max(void)
{
    float max_voltage = 0.0f;
    uint16_t valid_count = 0;

    for (uint16_t i = 0; i < CURVE_MAX_DATA_POINTS; i++)
    {
        float voltage = g_voltage_chart.voltage_buffer[i];

        // Only consider valid data (non-negative)
        if (voltage >= 0.0f)
        {
            if (valid_count == 0 || voltage > max_voltage)
            {
                max_voltage = voltage;
            }

            valid_count++;
        }
    }

    // Return 0 if no valid data
    if (valid_count == 0)
    {
        return 0.0f;
    }

    return max_voltage;
}

/**
 * @brief Get maximum current value from buffer
 * @return Maximum current value (mA)
 */
static float get_current_buffer_max(void)
{
    float max_current = 0.0f;
    uint16_t valid_count = 0;

    for (uint16_t i = 0; i < CURVE_MAX_DATA_POINTS; i++)
    {
        float current = g_current_chart.current_buffer[i];

        // Only consider valid data (non-negative)
        if (current >= 0.0f)
        {
            if (valid_count == 0 || current > max_current)
            {
                max_current = current;
            }

            valid_count++;
        }
    }

    // Return 0 if no valid data
    if (valid_count == 0)
    {
        return 0.0f;
    }

    return max_current;
}


/* ============================
   CURVE PAGE FUNCTIONS
============================ */

/**
 * @brief Initialize voltage chart
 */
static void init_voltage_chart(void)
{
    // Initialize voltage buffer - use negative values for invalid data
    for (uint16_t i = 0; i < CURVE_MAX_DATA_POINTS; i++)
    {
        g_voltage_chart.voltage_buffer[i] = -1.0f;
    }

    g_voltage_chart.write_index = 0;
    g_voltage_chart.last_update_time = 0;
    g_voltage_chart.initialized = 1;
    // Initialize voltage range
    g_voltage_chart.current_range = DEFAULT_VOLTAGE_RANGE_INDEX;
    g_voltage_chart.pending_range = DEFAULT_VOLTAGE_RANGE_INDEX;
    g_voltage_chart.range_change_pending = 0;
    // Initialize voltage curve cache
    memset(&g_voltage_curve_cache, 0, sizeof(g_voltage_curve_cache));
}

/**
 * @brief Initialize current chart
 */
static void init_current_chart(void)
{
    // Initialize current buffer - use negative values for invalid data
    for (uint16_t i = 0; i < CURVE_MAX_DATA_POINTS; i++)
    {
        g_current_chart.current_buffer[i] = -1.0f;
    }

    g_current_chart.write_index = 0;
    g_current_chart.last_update_time = 0;
    g_current_chart.initialized = 1;
    // Initialize current range
    g_current_chart.current_range = DEFAULT_CURRENT_RANGE_INDEX;
    g_current_chart.pending_range = DEFAULT_CURRENT_RANGE_INDEX;
    g_current_chart.range_change_pending = 0;
    // Initialize current curve cache
    memset(&g_current_curve_cache, 0, sizeof(g_current_curve_cache));
}

/**
 * @brief Draw chart background (called once)
 */
static void draw_chart_background(void)
{
    // Draw waveform area gray background (protect border)
    lcd_fill_rectangle(CURVE_PROTECTED_X1, CURVE_PROTECTED_Y1,
                       CURVE_PROTECTED_X2, CURVE_PROTECTED_Y2, LCD_COLOR_DARK_GRAY);
    // Draw border (draw last to ensure on top layer)
    lcd_draw_rectangle(CURVE_CHART_X1, CURVE_CHART_Y1, CURVE_CHART_X2, CURVE_CHART_Y2, LCD_COLOR_WHITE);
    // Draw voltage unit (left side, below 0 scale)
    lcd_show_ascii_string(CURVE_CHART_X1 - 30, CURVE_CHART_Y2 + 8, "(V)",
                          LCD_COLOR_ORANGE, LCD_COLOR_BLACK, CURVE_SCALE_FONT);
}

/**
 * @brief Draw voltage scale (left side)
 */
static void draw_voltage_scale(void)
{
    char buffer[16];
    const voltage_range_t *range = &g_voltage_ranges[g_voltage_chart.current_range];
    float min_v = range->min_v;
    float max_v = range->max_v;
    float step_v = range->step_v;
    // Calculate number of ticks
    int num_ticks = (int)((max_v - min_v) / step_v) + 1;

    if (num_ticks > 20)
    {
        num_ticks = 20;
    }

    // Draw ticks and values
    for (int i = 0; i < num_ticks; i++)
    {
        float voltage = min_v + i * step_v;

        if (voltage > max_v + 0.01f)
        {
            break;
        }

        uint16_t y = voltage_to_current_y(voltage);

        // Draw tick line (white)
        if (y >= CURVE_PROTECTED_Y1 && y <= CURVE_PROTECTED_Y2)
        {
            lcd_draw_line(CURVE_CHART_X1 - 5, y, CURVE_CHART_X1, y, LCD_COLOR_WHITE);
        }

        // Format voltage value
        format_voltage_string(voltage, buffer, sizeof(buffer));
        // Display on left side, voltage scale values in orange
        lcd_show_ascii_string(CURVE_CHART_X1 - 30, y - 5, buffer,
                              LCD_COLOR_ORANGE, LCD_COLOR_BLACK, CURVE_SCALE_FONT);
    }
}

/**
 * @brief Draw current scale (right side)
 */
static void draw_current_scale(void)
{
    char buffer[16];
    const current_range_t *range = &g_current_ranges[g_current_chart.current_range];
    float min_a = range->min_a;
    float max_a = range->max_a;
    float step_a = range->step_a;
    // Determine if using A unit
    uint8_t use_ampere = (max_a >= 1000.0f);
    // Dynamically draw current unit (with parentheses)
    const char *unit_str;

    if (use_ampere)
    {
        // Range maximum ≥1000mA, display (A) unit
        unit_str = "(A)";
    }
    else
    {
        // Range maximum <1000mA, display (mA) unit
        unit_str = "(mA)";
    }

    // Draw unit (at chart bottom, below 0 scale)
    // First clear previous unit display area
    lcd_fill_rectangle(CURVE_CHART_X2 + 10, CURVE_CHART_Y2 + 8, CURVE_CHART_X2 + 50, CURVE_CHART_Y2 + 20, LCD_COLOR_BLACK);
    lcd_show_ascii_string(CURVE_CHART_X2 + 10, CURVE_CHART_Y2 + 8, unit_str,
                          LCD_COLOR_DARK_BLUE, LCD_COLOR_BLACK, CURVE_SCALE_FONT);
    // Calculate number of ticks
    int num_ticks = (int)((max_a - min_a) / step_a) + 1;

    if (num_ticks > 20)
    {
        num_ticks = 20;
    }

    // Draw ticks and values
    for (int i = 0; i < num_ticks; i++)
    {
        float current = min_a + i * step_a;

        if (current > max_a + 0.01f)
        {
            break;
        }

        uint16_t y = current_to_current_y(current);

        // Draw tick line (white)
        if (y >= CURVE_PROTECTED_Y1 && y <= CURVE_PROTECTED_Y2)
        {
            lcd_draw_line(CURVE_CHART_X2, y, CURVE_CHART_X2 + 5, y, LCD_COLOR_WHITE);
        }

        // Before drawing, clear this scale value display area
        int16_t clear_x1 = CURVE_CHART_X2 + 10;
        int16_t clear_y1 = y - 5;
        int16_t clear_x2 = CURVE_CHART_X2 + 55;
        int16_t clear_y2 = y + 4;

        // Ensure clear area is within screen bounds
        if (clear_y1 < 0)
        {
            clear_y1 = 0;
        }

        if (clear_y2 > 319)
        {
            clear_y2 = 319;
        }

        lcd_fill_rectangle(clear_x1, clear_y1, clear_x2, clear_y2, LCD_COLOR_BLACK);

        if (use_ampere)
        {
            // A unit mode: convert current to A
            current = current / 1000.0f;

            // For A unit, consistently show two decimal places
            if (step_a >= 2000.0f)
            {
                // Step ≥2A: show two decimal places (integers will show .00)
                snprintf(buffer, sizeof(buffer), "%.2f", current);
            }
            else if (step_a >= 1000.0f)
            {
                // Step 1A: show two decimal places (1A shows as 1.00)
                snprintf(buffer, sizeof(buffer), "%.2f", current);
            }
            else
            {
                // Step <1000mA (<1A): show two decimal places
                snprintf(buffer, sizeof(buffer), "%.2f", current);
            }
        }
        else
        {
            // mA unit mode
            if (step_a < 1.0f)
            {
                // Step <1mA: show two decimal places (0.50, 1.00, 1.50...)
                snprintf(buffer, sizeof(buffer), "%.2f", current);
            }
            else if (step_a < 2.0f)
            {
                // Step 1mA: 0-9mA range
                if (current < 10.0f)
                {
                    snprintf(buffer, sizeof(buffer), "%.2f", current); // 1.00, 2.00...
                }
                else
                {
                    snprintf(buffer, sizeof(buffer), "%.1f", current); // 10.0, 11.0...
                }
            }
            else if (step_a < 10.0f)
            {
                // Step 2-9mA: e.g., 0-18mA range (2mA step)
                if (current < 10.0f)
                {
                    snprintf(buffer, sizeof(buffer), "%.2f", current); // 2.00, 4.00...
                }
                else if (current < 100.0f)
                {
                    snprintf(buffer, sizeof(buffer), "%.1f", current); // 10.0, 12.0...
                }
                else
                {
                    snprintf(buffer, sizeof(buffer), "%.0f", current); // 100, 120...
                }
            }
            else if (step_a < 100.0f)
            {
                // Step 10-99mA: e.g., 0-90mA range (10mA step)
                if (current < 100.0f)
                {
                    snprintf(buffer, sizeof(buffer), "%.1f", current); // 10.0, 20.0...
                }
                else
                {
                    snprintf(buffer, sizeof(buffer), "%.0f", current); // 100, 200...
                }
            }
            else
            {
                // Step ≥100mA: show integer
                snprintf(buffer, sizeof(buffer), "%.0f", current);
            }
        }

        // Display on right side, current scale values in dark blue
        lcd_show_ascii_string(CURVE_CHART_X2 + 10, y - 5, buffer,
                              LCD_COLOR_DARK_BLUE, LCD_COLOR_BLACK, CURVE_SCALE_FONT);
    }

    // Special handling: draw 0 scale (at bottom)
    uint16_t y_zero = current_to_current_y(0.0f);
    // Draw 0 tick line
    lcd_draw_line(CURVE_CHART_X2, y_zero, CURVE_CHART_X2 + 5, y_zero, LCD_COLOR_WHITE);
    // Clear 0 scale display area
    int16_t clear_x1 = CURVE_CHART_X2 + 10;
    int16_t clear_y1 = y_zero - 8;
    int16_t clear_x2 = CURVE_CHART_X2 + 55;
    int16_t clear_y2 = y_zero + 4;

    if (clear_y1 < 0)
    {
        clear_y1 = 0;
    }

    if (clear_y2 > 319)
    {
        clear_y2 = 319;
    }

    lcd_fill_rectangle(clear_x1, clear_y1, clear_x2, clear_y2, LCD_COLOR_BLACK);
    // Fixed display of 0.00 (regardless of range)
    lcd_show_ascii_string(CURVE_CHART_X2 + 10, y_zero - 8, "0.00",
                          LCD_COLOR_DARK_BLUE, LCD_COLOR_BLACK, CURVE_SCALE_FONT);
}

#if ENABLE_DEBUG_INFO
/**
 * @brief Draw voltage information (top-left corner)
 */
static void draw_voltage_info(void)
{
    char buffer[32];
    // Draw black background rectangle to cover old info
    lcd_fill_rectangle(DEBUG_VOLTAGE_INFO_X - 2, DEBUG_VOLTAGE_INFO_Y - 2,
                       DEBUG_VOLTAGE_INFO_X + DEBUG_VOLTAGE_INFO_WIDTH,
                       DEBUG_VOLTAGE_INFO_Y + DEBUG_VOLTAGE_INFO_HEIGHT, LCD_COLOR_BLACK);
    // Draw voltage range
    snprintf(buffer, sizeof(buffer), "V:%s", g_voltage_ranges[g_voltage_chart.current_range].name);
    lcd_show_ascii_string(DEBUG_VOLTAGE_INFO_X, DEBUG_VOLTAGE_INFO_Y, buffer,
                          LCD_COLOR_LIGHT_ORANGE, LCD_COLOR_BLACK, CURVE_SCALE_FONT);
    // Draw current voltage value
    snprintf(buffer, sizeof(buffer), "%.3fV", g_current_voltage);
    lcd_show_ascii_string(DEBUG_VOLTAGE_INFO_X, DEBUG_VOLTAGE_INFO_Y + 12, buffer,
                          LCD_COLOR_LIGHT_ORANGE, LCD_COLOR_BLACK, CURVE_SCALE_FONT);
}

/**
 * @brief Draw current information (top-right corner)
 */
static void draw_current_info(void)
{
    char buffer[32];
    // Draw black background rectangle to cover old info
    lcd_fill_rectangle(DEBUG_CURRENT_INFO_X - 2, DEBUG_CURRENT_INFO_Y - 2,
                       DEBUG_CURRENT_INFO_X + DEBUG_CURRENT_INFO_WIDTH,
                       DEBUG_CURRENT_INFO_Y + DEBUG_CURRENT_INFO_HEIGHT, LCD_COLOR_BLACK);
    // Draw current range
    snprintf(buffer, sizeof(buffer), "I:%s", g_current_ranges[g_current_chart.current_range].name);
    lcd_show_ascii_string(DEBUG_CURRENT_INFO_X, DEBUG_CURRENT_INFO_Y, buffer,
                          LCD_COLOR_DARK_BLUE, LCD_COLOR_BLACK, CURVE_SCALE_FONT);

    // Draw current value (choose appropriate unit based on current)
    if (g_current_current < 1000.0f)
    {
        snprintf(buffer, sizeof(buffer), "%.1fmA", g_current_current);
    }
    else
    {
        snprintf(buffer, sizeof(buffer), "%.2fA", g_current_current / 1000.0f);
    }

    lcd_show_ascii_string(DEBUG_CURRENT_INFO_X, DEBUG_CURRENT_INFO_Y + 12, buffer,
                          LCD_COLOR_DARK_BLUE, LCD_COLOR_BLACK, CURVE_SCALE_FONT);
}

/**
 * @brief Clear information display area
 */
static void clear_info_area(void)
{
    // Clear all information display areas
    lcd_fill_rectangle(DEBUG_FPS_X - 2, DEBUG_FPS_Y - 8, DEBUG_FPS_X + 120, DEBUG_FPS_Y + 8, LCD_COLOR_BLACK);
}

/**
 * @brief Draw information display
 */
static void draw_info_display(void)
{
    char buffer[32];
    // Clear information area
    clear_info_area();
    // Draw FPS and CPU
    snprintf(buffer, sizeof(buffer), "FPS:%.1f CPU:%.1f%%", g_perf.current_fps, g_perf.cpu_usage);
    lcd_show_ascii_string(DEBUG_FPS_X, DEBUG_FPS_Y, buffer, LCD_COLOR_GREEN, LCD_COLOR_BLACK, CURVE_SCALE_FONT);
}

#endif

/**
 * @brief Check if voltage range needs changing - immediate change version
 * @param new_voltage New voltage value (V)
 */
static void check_voltage_range_change(float new_voltage)
{
    static uint8_t check_counter = 0;

    // Check every 5 updates
    if (++check_counter < 5)
    {
        return;
    }

    check_counter = 0;
    // Get current range
    const voltage_range_t *current_range = &g_voltage_ranges[g_voltage_chart.current_range];
    float current_max = current_range->max_v;
    float current_min = current_range->min_v;
    // Get maximum value from buffer
    float buffer_max = get_voltage_buffer_max();
    float max_value = (new_voltage > buffer_max) ? new_voltage : buffer_max;

    // Check if need to increase range
    if (max_value > current_max)
    {
        // Find suitable range: first range with max voltage > max_value
        uint8_t target_range = g_voltage_chart.current_range;

        for (uint8_t i = g_voltage_chart.current_range + 1; i < VOLTAGE_RANGES_COUNT; i++)
        {
            if (max_value <= g_voltage_ranges[i].max_v)
            {
                target_range = i;
                break;
            }
        }

        // If no suitable range found (exceeds maximum range), use maximum range
        if (max_value > g_voltage_ranges[VOLTAGE_RANGES_COUNT - 1].max_v)
        {
            target_range = VOLTAGE_RANGES_COUNT - 1;
        }

        // If target range differs from current, switch
        if (target_range != g_voltage_chart.current_range)
        {
            g_voltage_chart.pending_range = target_range;
            g_voltage_chart.range_change_pending = 1;
        }
    }
    // Check if need to decrease range
    else if (max_value < current_max)
    {
        // Find suitable range: last range with max voltage >= max_value
        uint8_t target_range = g_voltage_chart.current_range;

        // Search downward from current range
        for (int8_t i = g_voltage_chart.current_range - 1; i >= 0; i--)
        {
            // Ensure after downscaling still can display max value, keep 10% margin
            if (max_value <= g_voltage_ranges[i].max_v)
            {
                target_range = i;
            }
            else
            {
                // If can't go lower, keep current or last suitable
                break;
            }
        }

        // If target range differs from current, and target range min <= current min
        if (target_range != g_voltage_chart.current_range &&
                g_voltage_ranges[target_range].min_v <= current_min)
        {
            g_voltage_chart.pending_range = target_range;
            g_voltage_chart.range_change_pending = 1;
        }
    }
}

/**
 * @brief Check if current range needs changing - immediate change version
 * @param new_current New current value (mA)
 */
static void check_current_range_change(float new_current)
{
    static uint8_t check_counter = 0;

    // Check every 5 updates
    if (++check_counter < 5)
    {
        return;
    }

    check_counter = 0;
    // Get current range
    const current_range_t *current_range = &g_current_ranges[g_current_chart.current_range];
    float current_max = current_range->max_a;
    float current_min = current_range->min_a;
    // Get maximum value from buffer
    float buffer_max = get_current_buffer_max();
    float max_value = (new_current > buffer_max) ? new_current : buffer_max;

    // Check if need to increase range
    if (max_value > current_max)
    {
        // Find suitable range: first range with max current > max_value
        uint8_t target_range = g_current_chart.current_range;

        for (uint8_t i = g_current_chart.current_range + 1; i < CURRENT_RANGES_COUNT; i++)
        {
            if (max_value <= g_current_ranges[i].max_a)
            {
                target_range = i;
                break;
            }
        }

        // If no suitable range found (exceeds maximum range), use maximum range
        if (max_value > g_current_ranges[CURRENT_RANGES_COUNT - 1].max_a)
        {
            target_range = CURRENT_RANGES_COUNT - 1;
        }

        // If target range differs from current, switch
        if (target_range != g_current_chart.current_range)
        {
            g_current_chart.pending_range = target_range;
            g_current_chart.range_change_pending = 1;
        }
    }
    // Check if need to decrease range
    else if (max_value < current_max)
    {
        // Find suitable range: last range with max current >= max_value
        uint8_t target_range = g_current_chart.current_range;

        // Search downward from current range
        for (int8_t i = g_current_chart.current_range - 1; i >= 0; i--)
        {
            // Ensure after downscaling still can display max value, keep 10% margin
            if (max_value <= g_current_ranges[i].max_a)
            {
                target_range = i;
            }
            else
            {
                // If can't go lower, keep current or last suitable
                break;
            }
        }

        // If target range differs from current, and target range min <= current min
        if (target_range != g_current_chart.current_range &&
                g_current_ranges[target_range].min_a <= current_min)
        {
            g_current_chart.pending_range = target_range;
            g_current_chart.range_change_pending = 1;
        }
    }
}

/**
 * @brief Apply voltage range change
 */
static void apply_voltage_range_change(void)
{
    if (!g_voltage_chart.range_change_pending)
    {
        return;
    }

    uint8_t old_range = g_voltage_chart.current_range;
    uint8_t new_range = g_voltage_chart.pending_range;

    // 1. Erase orange voltage curve under old range
    for (uint16_t i = 0; i < CURVE_MAX_DATA_POINTS; i++)
    {
        float voltage = g_voltage_chart.voltage_buffer[i];

        if (voltage < 0.0f)
        {
            continue; // Negative value indicates invalid data
        }

        int16_t x = CURVE_PROTECTED_X1 + i * LOCAL_SPEED_MULTIPLIER;

        if (x > CURVE_PROTECTED_X2)
        {
            continue;
        }

        // Calculate Y coordinate with old range
        uint16_t old_y = voltage_to_y(voltage, old_range);
        // Erase this point and adjacent points
        draw_point_safe(x, old_y, LCD_COLOR_DARK_GRAY);
        draw_point_safe(x - 1, old_y, LCD_COLOR_DARK_GRAY);
        draw_point_safe(x + 1, old_y, LCD_COLOR_DARK_GRAY);
        draw_point_safe(x, old_y - 1, LCD_COLOR_DARK_GRAY);
        draw_point_safe(x, old_y + 1, LCD_COLOR_DARK_GRAY);
    }

    // 2. Update voltage range
    g_voltage_chart.current_range = new_range;
    g_voltage_chart.range_change_pending = 0;
    // 3. Clear left voltage scale area
    int16_t clear_x1 = CURVE_CHART_X1 - 50;

    if (clear_x1 < 0)
    {
        clear_x1 = 0;
    }

    lcd_fill_rectangle(clear_x1, CURVE_CHART_Y1 + 1, CURVE_CHART_X1 - 1, CURVE_CHART_Y2 - 1, LCD_COLOR_BLACK);
    // 4. Draw new voltage scale
    draw_voltage_scale();
    // 5. Redraw orange voltage curve
    draw_voltage_curve_optimized();
    // 6. Update voltage info display (debug mode only)
#if ENABLE_DEBUG_INFO
    draw_voltage_info();
#endif
}

/**
 * @brief Apply current range change
 */
static void apply_current_range_change(void)
{
    if (!g_current_chart.range_change_pending)
    {
        return;
    }

    uint8_t old_range = g_current_chart.current_range;
    uint8_t new_range = g_current_chart.pending_range;

    // 1. Erase blue current curve under old range
    for (uint16_t i = 0; i < CURVE_MAX_DATA_POINTS; i++)
    {
        float current = g_current_chart.current_buffer[i];

        if (current < 0.0f)
        {
            continue; // Negative value indicates invalid data
        }

        int16_t x = CURVE_PROTECTED_X1 + i * LOCAL_SPEED_MULTIPLIER;

        if (x > CURVE_PROTECTED_X2)
        {
            continue;
        }

        // Calculate Y coordinate with old range
        uint16_t old_y = current_to_y(current, old_range);
        // Erase this point and adjacent points
        draw_point_safe(x, old_y, LCD_COLOR_DARK_GRAY);
        draw_point_safe(x - 1, old_y, LCD_COLOR_DARK_GRAY);
        draw_point_safe(x + 1, old_y, LCD_COLOR_DARK_GRAY);
        draw_point_safe(x, old_y - 1, LCD_COLOR_DARK_GRAY);
        draw_point_safe(x, old_y + 1, LCD_COLOR_DARK_GRAY);
    }

    // 2. Update current range
    g_current_chart.current_range = new_range;
    g_current_chart.range_change_pending = 0;
    // 3. Clear right current scale area
    int16_t clear_x2 = CURVE_CHART_X2 + 50;

    if (clear_x2 > 479)
    {
        clear_x2 = 479;
    }

    lcd_fill_rectangle(CURVE_CHART_X2 + 1, CURVE_CHART_Y1 + 1, clear_x2, CURVE_CHART_Y2 - 1, LCD_COLOR_BLACK);
    // 4. Draw new current scale
    draw_current_scale();
    // 5. Redraw blue current curve
    draw_current_curve_optimized();
    // 6. Redisplay current value (unit may change)
    display_current_value_fast(g_current_current);
    // 7. Update current info display (debug mode only)
#if ENABLE_DEBUG_INFO
    draw_current_info();
#endif
}

/**
 * @brief Optimized voltage curve drawing - fixes discontinuity during voltage jumps
 */
static void draw_voltage_curve_optimized(void)
{
    // Initialize voltage curve cache
    if (!g_voltage_curve_cache.initialized)
    {
        for (int i = 0; i < CURVE_MAX_DATA_POINTS; i++)
        {
            g_voltage_curve_cache.prev_valid[i] = 0;
        }

        g_voltage_curve_cache.initialized = 1;
    }

    // Calculate current frame coordinates for each point
    uint16_t current_y[CURVE_MAX_DATA_POINTS];
    uint8_t current_valid[CURVE_MAX_DATA_POINTS];

    for (uint16_t i = 0; i < CURVE_MAX_DATA_POINTS; i++)
    {
        uint16_t idx = (g_voltage_chart.write_index + i) % CURVE_MAX_DATA_POINTS;
        float voltage = g_voltage_chart.voltage_buffer[idx];

        // Modified condition: negative values indicate invalid data, 0 is valid voltage
        if (voltage < 0.0f)
        {
            current_valid[i] = 0;
            continue;
        }

        int16_t x = CURVE_PROTECTED_X1 + i * LOCAL_SPEED_MULTIPLIER;

        if (x > CURVE_PROTECTED_X2)
        {
            current_valid[i] = 0;
            continue;
        }

        current_y[i] = voltage_to_current_y(voltage);
        current_valid[i] = 1;
    }

    // Process each line segment
    for (uint16_t i = 0; i < CURVE_MAX_DATA_POINTS - 1; i++)
    {
        int16_t x1 = CURVE_PROTECTED_X1 + i * LOCAL_SPEED_MULTIPLIER;
        int16_t x2 = CURVE_PROTECTED_X1 + (i + 1) * LOCAL_SPEED_MULTIPLIER;
        // Check if both points of current segment are valid
        uint8_t current_valid1 = current_valid[i];
        uint8_t current_valid2 = current_valid[i + 1];
        // Check if previous frame this segment was valid
        uint8_t prev_valid1 = g_voltage_curve_cache.prev_valid[i];
        uint8_t prev_valid2 = g_voltage_curve_cache.prev_valid[i + 1];

        // Case 1: Both points of current segment are valid - need to draw
        if (current_valid1 && current_valid2)
        {
            uint16_t y1 = current_y[i];
            uint16_t y2 = current_y[i + 1];

            // If previous frame this segment was also valid, erase old segment first
            if (prev_valid1 && prev_valid2)
            {
                uint16_t prev_y1 = g_voltage_curve_cache.prev_y_buffer[i];
                uint16_t prev_y2 = g_voltage_curve_cache.prev_y_buffer[i + 1];
                // Directly use optimized line drawing to erase old segment
                draw_line_fast(x1, prev_y1, x2, prev_y2, LCD_COLOR_DARK_GRAY);
            }

            // Draw new segment
            draw_line_fast(x1, y1, x2, y2, LCD_COLOR_ORANGE);
        }
        // Case 2: Only one point of current segment is valid - special handling to prevent discontinuity
        else if (current_valid1 || current_valid2)
        {
            // Only one point valid, need to connect valid point to invalid point to avoid discontinuity
            uint16_t y1 = current_valid1 ? current_y[i] : 0;
            uint16_t y2 = current_valid2 ? current_y[i + 1] : 0;
            // Get previous valid point position (if any)
            static uint16_t last_valid_y = 0;
            static uint8_t has_last_valid = 0;

            // If current segment has only one valid point, connect to previous valid point
            if (current_valid1)
            {
                if (has_last_valid)
                {
                    // Connect from previous valid point to current valid point
                    draw_line_fast(x1 - LOCAL_SPEED_MULTIPLIER, last_valid_y, x1, y1, LCD_COLOR_ORANGE);
                }

                last_valid_y = y1;
                has_last_valid = 1;
            }

            // Erase old segment from previous frame (if existed)
            if (prev_valid1 && prev_valid2)
            {
                uint16_t prev_y1 = g_voltage_curve_cache.prev_y_buffer[i];
                uint16_t prev_y2 = g_voltage_curve_cache.prev_y_buffer[i + 1];
                draw_line_fast(x1, prev_y1, x2, prev_y2, LCD_COLOR_DARK_GRAY);
            }
        }
        // Case 3: Both points invalid, but previous frame valid - need to erase
        else if (prev_valid1 && prev_valid2)
        {
            uint16_t prev_y1 = g_voltage_curve_cache.prev_y_buffer[i];
            uint16_t prev_y2 = g_voltage_curve_cache.prev_y_buffer[i + 1];
            draw_line_fast(x1, prev_y1, x2, prev_y2, LCD_COLOR_DARK_GRAY);
        }

        // Update buffer
        if (current_valid[i])
        {
            g_voltage_curve_cache.prev_y_buffer[i] = current_y[i];
            g_voltage_curve_cache.prev_valid[i] = 1;
        }
        else
        {
            g_voltage_curve_cache.prev_valid[i] = 0;
        }
    }

    // Handle last point
    if (current_valid[CURVE_MAX_DATA_POINTS - 1])
    {
        g_voltage_curve_cache.prev_y_buffer[CURVE_MAX_DATA_POINTS - 1] = current_y[CURVE_MAX_DATA_POINTS - 1];
        g_voltage_curve_cache.prev_valid[CURVE_MAX_DATA_POINTS - 1] = 1;
    }
    else
    {
        g_voltage_curve_cache.prev_valid[CURVE_MAX_DATA_POINTS - 1] = 0;
    }
}

/**
 * @brief Optimized current curve drawing - fixes discontinuity during current jumps
 */
static void draw_current_curve_optimized(void)
{
    // Initialize current curve cache
    if (!g_current_curve_cache.initialized)
    {
        for (int i = 0; i < CURVE_MAX_DATA_POINTS; i++)
        {
            g_current_curve_cache.prev_valid[i] = 0;
        }

        g_current_curve_cache.initialized = 1;
    }

    // Calculate current frame coordinates for each point
    uint16_t current_y[CURVE_MAX_DATA_POINTS];
    uint8_t current_valid[CURVE_MAX_DATA_POINTS];

    for (uint16_t i = 0; i < CURVE_MAX_DATA_POINTS; i++)
    {
        uint16_t idx = (g_current_chart.write_index + i) % CURVE_MAX_DATA_POINTS;
        float current = g_current_chart.current_buffer[idx];

        // Modified condition: negative values indicate invalid data, 0 is valid current
        if (current < 0.0f)
        {
            current_valid[i] = 0;
            continue;
        }

        int16_t x = CURVE_PROTECTED_X1 + i * LOCAL_SPEED_MULTIPLIER;

        if (x > CURVE_PROTECTED_X2)
        {
            current_valid[i] = 0;
            continue;
        }

        current_y[i] = current_to_current_y(current);
        current_valid[i] = 1;
    }

    // Process each line segment
    for (uint16_t i = 0; i < CURVE_MAX_DATA_POINTS - 1; i++)
    {
        int16_t x1 = CURVE_PROTECTED_X1 + i * LOCAL_SPEED_MULTIPLIER;
        int16_t x2 = CURVE_PROTECTED_X1 + (i + 1) * LOCAL_SPEED_MULTIPLIER;
        // Check if both points of current segment are valid
        uint8_t current_valid1 = current_valid[i];
        uint8_t current_valid2 = current_valid[i + 1];
        // Check if previous frame this segment was valid
        uint8_t prev_valid1 = g_current_curve_cache.prev_valid[i];
        uint8_t prev_valid2 = g_current_curve_cache.prev_valid[i + 1];

        // Case 1: Both points of current segment are valid - need to draw
        if (current_valid1 && current_valid2)
        {
            uint16_t y1 = current_y[i];
            uint16_t y2 = current_y[i + 1];

            // If previous frame this segment was also valid, erase old segment first
            if (prev_valid1 && prev_valid2)
            {
                uint16_t prev_y1 = g_current_curve_cache.prev_y_buffer[i];
                uint16_t prev_y2 = g_current_curve_cache.prev_y_buffer[i + 1];
                // Directly use optimized line drawing to erase old segment
                draw_line_fast(x1, prev_y1, x2, prev_y2, LCD_COLOR_DARK_GRAY);
            }

            // Draw new segment
            draw_line_fast(x1, y1, x2, y2, LCD_COLOR_DARK_BLUE);
        }
        // Case 2: Only one point of current segment is valid - special handling to prevent discontinuity
        else if (current_valid1 || current_valid2)
        {
            // Only one point valid, need to connect valid point to invalid point to avoid discontinuity
            uint16_t y1 = current_valid1 ? current_y[i] : 0;
            uint16_t y2 = current_valid2 ? current_y[i + 1] : 0;
            // Get previous valid point position (if any)
            static uint16_t last_valid_y = 0;
            static uint8_t has_last_valid = 0;

            // If current segment has only one valid point, connect to previous valid point
            if (current_valid1)
            {
                if (has_last_valid)
                {
                    // Connect from previous valid point to current valid point
                    draw_line_fast(x1 - LOCAL_SPEED_MULTIPLIER, last_valid_y, x1, y1, LCD_COLOR_DARK_BLUE);
                }

                last_valid_y = y1;
                has_last_valid = 1;
            }

            // Erase old segment from previous frame (if existed)
            if (prev_valid1 && prev_valid2)
            {
                uint16_t prev_y1 = g_current_curve_cache.prev_y_buffer[i];
                uint16_t prev_y2 = g_current_curve_cache.prev_y_buffer[i + 1];
                draw_line_fast(x1, prev_y1, x2, prev_y2, LCD_COLOR_DARK_GRAY);
            }
        }
        // Case 3: Both points invalid, but previous frame valid - need to erase
        else if (prev_valid1 && prev_valid2)
        {
            uint16_t prev_y1 = g_current_curve_cache.prev_y_buffer[i];
            uint16_t prev_y2 = g_current_curve_cache.prev_y_buffer[i + 1];
            draw_line_fast(x1, prev_y1, x2, prev_y2, LCD_COLOR_DARK_GRAY);
        }

        // Update buffer
        if (current_valid[i])
        {
            g_current_curve_cache.prev_y_buffer[i] = current_y[i];
            g_current_curve_cache.prev_valid[i] = 1;
        }
        else
        {
            g_current_curve_cache.prev_valid[i] = 0;
        }
    }

    // Handle last point
    if (current_valid[CURVE_MAX_DATA_POINTS - 1])
    {
        g_current_curve_cache.prev_y_buffer[CURVE_MAX_DATA_POINTS - 1] = current_y[CURVE_MAX_DATA_POINTS - 1];
        g_current_curve_cache.prev_valid[CURVE_MAX_DATA_POINTS - 1] = 1;
    }
    else
    {
        g_current_curve_cache.prev_valid[CURVE_MAX_DATA_POINTS - 1] = 0;
    }
}

/**
 * @brief Display current voltage value at fixed interval (below curve, left side)
 * @param voltage Voltage value (V)
 */
static void display_voltage_value_fast(float voltage)
{
    char buffer[CURVE_VOLTAGE_MAX_CHARS + 1];

    // Choose display format based on voltage value
    if (voltage < 10.0f)
    {
        // Below 10V: display x.xxxV format
        snprintf(buffer, sizeof(buffer), "%.3fV", voltage);
    }
    else
    {
        // 10V and above: display xx.xxV format
        snprintf(buffer, sizeof(buffer), "%.2fV", voltage);
    }

    // Display new value
    lcd_show_ascii_string(CURVE_VOLTAGE_DISPLAY_X, CURVE_VOLTAGE_DISPLAY_Y, buffer,
                          CURVE_VOLTAGE_TEXT_COLOR, CURVE_VOLTAGE_BG_COLOR, CURVE_VALUE_DISPLAY_FONT);
}

/**
 * @brief High-efficiency current value display (below curve, right side) - clear background on unit change
 * @param current Current value (mA)
 */
static void display_current_value_fast(float current)
{
    static uint8_t last_unit_mode = 0; // 0: mA, 1: A
    char buffer[CURVE_CURRENT_MAX_CHARS + 1];
    // Determine current unit mode
    uint8_t current_unit_mode = (current >= 1000.0f) ? 1 : 0;

    // If unit mode changed, clear background
    if (current_unit_mode != last_unit_mode)
    {
        lcd_fill_rectangle(CURVE_CURRENT_DISPLAY_X, CURVE_CURRENT_DISPLAY_Y,
                           CURVE_CURRENT_DISPLAY_X + CURVE_CURRENT_DISPLAY_WIDTH,
                           CURVE_CURRENT_DISPLAY_Y + CURVE_CURRENT_DISPLAY_HEIGHT,
                           CURVE_CURRENT_BG_COLOR);
        last_unit_mode = current_unit_mode;
    }

    // Format display
    if (current_unit_mode)
    {
        // A mode
        snprintf(buffer, sizeof(buffer), "%.3fA", current / 1000.0f);
    }
    else
    {
        // mA mode
        int value = (int)(current * 10.0f + 0.5f);

        if (value > 9999)
        {
            value = 9999;
        }

        snprintf(buffer, sizeof(buffer), "%03d.%dmA", value / 10, value % 10);
    }

    // Display new value
    lcd_show_ascii_string(CURVE_CURRENT_DISPLAY_X, CURVE_CURRENT_DISPLAY_Y, buffer,
                          CURVE_CURRENT_TEXT_COLOR, CURVE_CURRENT_BG_COLOR, CURVE_VALUE_DISPLAY_FONT);
}

/**
 * @brief Update voltage chart - separate value display and waveform refresh
 * @param new_voltage New voltage value (V)
 */
static void update_voltage_chart(float new_voltage)
{
    uint32_t current_time = xTaskGetTickCount() * portTICK_PERIOD_MS;
    // Separate value display and waveform refresh
    static uint32_t last_value_display_time = 0;
    static uint32_t last_waveform_update_time = 0;

    /* ========== 1. Value Display Update ========== */
    // Use independent refresh rate CURVE_VALUE_DISPLAY_UPDATE_INTERVAL_MS
    if (current_time - last_value_display_time >= CURVE_VALUE_DISPLAY_UPDATE_INTERVAL_MS)
    {
        last_value_display_time = current_time;
        // Update current voltage value
        g_current_voltage = new_voltage;
        // Display voltage value
        display_voltage_value_fast(new_voltage);
    }

    /* ========== 2. Waveform and Range Update ========== */
    // Use original refresh rate GLOBAL_UPDATE_INTERVAL_MS
    if (current_time - last_waveform_update_time < GLOBAL_UPDATE_INTERVAL_MS)
    {
        return;
    }

    last_waveform_update_time = current_time;
    // Check and apply voltage range change
    check_voltage_range_change(new_voltage);
    apply_voltage_range_change();
    // Update voltage buffer
    g_voltage_chart.voltage_buffer[g_voltage_chart.write_index] = new_voltage;
    g_voltage_chart.write_index = (g_voltage_chart.write_index + 1) % CURVE_MAX_DATA_POINTS;

    // If not in range change, draw voltage curve
    if (!g_voltage_chart.range_change_pending)
    {
        draw_voltage_curve_optimized();
    }

    // Update voltage info display (debug mode only)
#if ENABLE_DEBUG_INFO
    draw_voltage_info();
#endif
}

/**
 * @brief Update current chart - separate value display and waveform refresh
 * @param new_current New current value (mA)
 */
static void update_current_chart(float new_current)
{
    uint32_t current_time = xTaskGetTickCount() * portTICK_PERIOD_MS;
    // Separate value display and waveform refresh
    static uint32_t last_value_display_time = 0;
    static uint32_t last_waveform_update_time = 0;

    /* ========== 1. Value Display Update ========== */
    // Use independent refresh rate CURVE_VALUE_DISPLAY_UPDATE_INTERVAL_MS
    if (current_time - last_value_display_time >= CURVE_VALUE_DISPLAY_UPDATE_INTERVAL_MS)
    {
        last_value_display_time = current_time;
        // Update current current value
        g_current_current = new_current;
        // Display current value
        display_current_value_fast(new_current);
    }

    /* ========== 2. Waveform and Range Update ========== */
    // Use original refresh rate GLOBAL_UPDATE_INTERVAL_MS
    if (current_time - last_waveform_update_time < GLOBAL_UPDATE_INTERVAL_MS)
    {
        return;
    }

    last_waveform_update_time = current_time;
    // Check and apply current range change
    check_current_range_change(new_current);
    apply_current_range_change();
    // Update current buffer
    g_current_chart.current_buffer[g_current_chart.write_index] = new_current;
    g_current_chart.write_index = (g_current_chart.write_index + 1) % CURVE_MAX_DATA_POINTS;

    // If not in range change, draw current curve
    if (!g_current_chart.range_change_pending)
    {
        draw_current_curve_optimized();
    }

    // Update current info display (debug mode only)
#if ENABLE_DEBUG_INFO
    draw_current_info();
#endif
}

/**
 * @brief Show INA226 voltage and current curve (Curve page main function)
 */
static void show_ina226_curve(void)
{
    static ina226_t received_ina226_data;

    // Initialize charts
    if (!g_voltage_chart.initialized || !g_current_chart.initialized)
    {
        init_voltage_chart();
        init_current_chart();
        draw_chart_background();
        draw_voltage_scale();
        draw_current_scale();
#if ENABLE_DEBUG_INFO
        draw_voltage_info();
        draw_current_info();
        init_perf_stats();
        draw_info_display();
#endif
    }

    // Get voltage/current data from message queue
    if (xQueueReceive(ina226_value_handle, &received_ina226_data, 0) == pdPASS)
    {
        float voltage_v = received_ina226_data.BusVoltage;
        float current_ma = received_ina226_data.Current; // Assuming INA226 returns current in mA
        update_voltage_chart(voltage_v);
        update_current_chart(current_ma);
    }

    // Update performance statistics (debug mode only)
#if ENABLE_DEBUG_INFO
    update_perf_stats();
#endif
}


/* ============================
   VALUE PAGE FUNCTIONS
============================ */

/**
 * @brief Display voltage value on value page
 * @param voltage Voltage value (V)
 */
static void display_voltage_value_on_page(float voltage)
{
    char buffer[VALUE_PAGE_VOLTAGE_MAX_CHARS + 1];

    // Choose display format based on voltage value
    if (voltage < 0.01f)
    {
        // Very small voltage: display 0.000
        snprintf(buffer, sizeof(buffer), "0.000");
    }
    else if (voltage < 1.0f)
    {
        // Less than 1V: show three decimal places
        snprintf(buffer, sizeof(buffer), "%.3f", voltage);
    }
    else if (voltage < 10.0f)
    {
        // 1-10V: show three decimal places
        snprintf(buffer, sizeof(buffer), "%.3f", voltage);
    }
    else
    {
        // Above 10V: show two decimal places
        snprintf(buffer, sizeof(buffer), "%.2f", voltage);
    }

    // Display voltage value (without unit)
    lcd_show_ascii_string(VALUE_PAGE_VOLTAGE_X, VALUE_PAGE_VOLTAGE_Y, buffer,
                          VALUE_PAGE_VOLTAGE_TEXT_COLOR, VALUE_PAGE_VOLTAGE_BG_COLOR, VALUE_PAGE_MAIN_FONT);
    // Display voltage unit (separately)
    lcd_show_ascii_string(VALUE_PAGE_VOLTAGE_UNIT_X, VALUE_PAGE_VOLTAGE_UNIT_Y, VALUE_PAGE_VOLTAGE_UNIT,
                          VALUE_PAGE_VOLTAGE_TEXT_COLOR, VALUE_PAGE_VOLTAGE_BG_COLOR, VALUE_PAGE_UNIT_FONT);
}

/**
 * @brief Display current value on value page
 * @param current Current value (mA)
 */
static void display_current_value_on_page(float current)
{
    static uint8_t last_unit_mode = 0; // 0: mA, 1: A
    static char last_buffer[VALUE_PAGE_CURRENT_MAX_CHARS + 1] = {0};
    char buffer[VALUE_PAGE_CURRENT_MAX_CHARS + 1];
    uint8_t current_unit_mode = (current >= 1000.0f) ? 1 : 0;

    // Determine unit mode - per requirements: <1A show xxx.xmA, ≥1A show x.xxxA
    if (current < 1000.0f)
    {
        // Less than 1A (1000mA): display mA unit, format: xxx.xmA
        // Round value to one decimal place
        int value = (int)(current * 10.0f + 0.5f);

        // Limit max value 9999 (999.9mA)
        if (value > 9999)
        {
            value = 9999;
        }

        // Format as xxx.x
        snprintf(buffer, sizeof(buffer), "%03d.%d", value / 10, value % 10);

        // Clear old display area if unit mode changed or value changed
        if (current_unit_mode != last_unit_mode || strcmp(buffer, last_buffer) != 0)
        {
            // Clear entire numeric display area (including possible leftover characters)
            // Numeric area: from value X coordinate, width calculated based on max chars
            int16_t clear_x1 = VALUE_PAGE_CURRENT_X;
            int16_t clear_y1 = VALUE_PAGE_CURRENT_Y;
            int16_t clear_x2 = VALUE_PAGE_CURRENT_X + VALUE_PAGE_CURRENT_MAX_CHARS * VALUE_PAGE_MAIN_FONT_WIDTH;
            int16_t clear_y2 = VALUE_PAGE_CURRENT_Y + VALUE_PAGE_MAIN_FONT_HEIGHT;

            // Ensure within screen bounds
            if (clear_x1 < 0)
            {
                clear_x1 = 0;
            }

            if (clear_x2 > 479)
            {
                clear_x2 = 479;
            }

            if (clear_y1 < 0)
            {
                clear_y1 = 0;
            }

            if (clear_y2 > 319)
            {
                clear_y2 = 319;
            }

            lcd_fill_rectangle(clear_x1, clear_y1, clear_x2, clear_y2, VALUE_PAGE_CURRENT_BG_COLOR);
            // Clear unit area - based on actual unit display position
            // mA mode: unit area needs to clear "mA" or possible "A" areas
            // First clear possible "A" area (smaller)
            clear_x1 = VALUE_PAGE_CURRENT_UNIT_X;
            clear_y1 = VALUE_PAGE_CURRENT_UNIT_Y;
            clear_x2 = VALUE_PAGE_CURRENT_UNIT_X + 2 * VALUE_PAGE_UNIT_FONT_WIDTH; // "A" width
            clear_y2 = VALUE_PAGE_CURRENT_UNIT_Y + VALUE_PAGE_UNIT_FONT_HEIGHT;
            lcd_fill_rectangle(clear_x1, clear_y1, clear_x2, clear_y2, VALUE_PAGE_CURRENT_BG_COLOR);
            // Then clear possible "mA" area (larger, includes previous area)
            clear_x1 = VALUE_PAGE_CURRENT_UNIT_X;
            clear_y1 = VALUE_PAGE_CURRENT_UNIT_Y;
            clear_x2 = VALUE_PAGE_CURRENT_UNIT_X + 3 * VALUE_PAGE_UNIT_FONT_WIDTH; // "mA" width
            clear_y2 = VALUE_PAGE_CURRENT_UNIT_Y + VALUE_PAGE_UNIT_FONT_HEIGHT;
            lcd_fill_rectangle(clear_x1, clear_y1, clear_x2, clear_y2, VALUE_PAGE_CURRENT_BG_COLOR);
            last_unit_mode = current_unit_mode;
            strcpy(last_buffer, buffer);
        }

        // Display current value (without unit)
        lcd_show_ascii_string(VALUE_PAGE_CURRENT_X, VALUE_PAGE_CURRENT_Y, buffer,
                              VALUE_PAGE_CURRENT_TEXT_COLOR, VALUE_PAGE_CURRENT_BG_COLOR, VALUE_PAGE_MAIN_FONT);
        // Display current unit (separately)
        lcd_show_ascii_string(VALUE_PAGE_CURRENT_UNIT_X, VALUE_PAGE_CURRENT_UNIT_Y, "mA",
                              VALUE_PAGE_CURRENT_TEXT_COLOR, VALUE_PAGE_CURRENT_BG_COLOR, VALUE_PAGE_UNIT_FONT);
    }
    else
    {
        // 1A and above (1000mA): display A unit, format: x.xxxA
        float current_a = current / 1000.0f;

        // Ensure display format x.xxx, max to 8A
        if (current_a < 10.0f)
        {
            // 1-9.999A, show three decimal places
            // Convert to integer representation for precise decimal control
            int value = (int)(current_a * 1000.0f + 0.5f);
            snprintf(buffer, sizeof(buffer), "%d.%03d", value / 1000, value % 1000);
        }
        else
        {
            // Above 10A (theoretically won't exceed 8A, but for safety)
            snprintf(buffer, sizeof(buffer), "%.3f", current_a);
        }

        // Clear old display area if unit mode changed or value changed
        if (current_unit_mode != last_unit_mode || strcmp(buffer, last_buffer) != 0)
        {
            // Clear entire numeric display area (including possible leftover characters)
            int16_t clear_x1 = VALUE_PAGE_CURRENT_X;
            int16_t clear_y1 = VALUE_PAGE_CURRENT_Y;
            int16_t clear_x2 = VALUE_PAGE_CURRENT_X + VALUE_PAGE_CURRENT_MAX_CHARS * VALUE_PAGE_MAIN_FONT_WIDTH;
            int16_t clear_y2 = VALUE_PAGE_CURRENT_Y + VALUE_PAGE_MAIN_FONT_HEIGHT;

            // Ensure within screen bounds
            if (clear_x1 < 0)
            {
                clear_x1 = 0;
            }

            if (clear_x2 > 479)
            {
                clear_x2 = 479;
            }

            if (clear_y1 < 0)
            {
                clear_y1 = 0;
            }

            if (clear_y2 > 319)
            {
                clear_y2 = 319;
            }

            lcd_fill_rectangle(clear_x1, clear_y1, clear_x2, clear_y2, VALUE_PAGE_CURRENT_BG_COLOR);
            // Clear unit area - based on actual unit display position
            // A mode: unit area needs to clear "A" or possible "mA" areas
            // First clear possible "mA" area (larger)
            clear_x1 = VALUE_PAGE_CURRENT_UNIT_X;
            clear_y1 = VALUE_PAGE_CURRENT_UNIT_Y;
            clear_x2 = VALUE_PAGE_CURRENT_UNIT_X + 3 * VALUE_PAGE_UNIT_FONT_WIDTH; // "mA" width
            clear_y2 = VALUE_PAGE_CURRENT_UNIT_Y + VALUE_PAGE_UNIT_FONT_HEIGHT;
            lcd_fill_rectangle(clear_x1, clear_y1, clear_x2, clear_y2, VALUE_PAGE_CURRENT_BG_COLOR);
            // Then clear possible "A" area (smaller, included in previous area, but clear for clarity)
            clear_x1 = VALUE_PAGE_CURRENT_UNIT_X;
            clear_y1 = VALUE_PAGE_CURRENT_UNIT_Y;
            clear_x2 = VALUE_PAGE_CURRENT_UNIT_X + 2 * VALUE_PAGE_UNIT_FONT_WIDTH; // "A" width
            clear_y2 = VALUE_PAGE_CURRENT_UNIT_Y + VALUE_PAGE_UNIT_FONT_HEIGHT;
            lcd_fill_rectangle(clear_x1, clear_y1, clear_x2, clear_y2, VALUE_PAGE_CURRENT_BG_COLOR);
            last_unit_mode = current_unit_mode;
            strcpy(last_buffer, buffer);
        }

        // Display current value (without unit)
        lcd_show_ascii_string(VALUE_PAGE_CURRENT_X, VALUE_PAGE_CURRENT_Y, buffer,
                              VALUE_PAGE_CURRENT_TEXT_COLOR, VALUE_PAGE_CURRENT_BG_COLOR, VALUE_PAGE_MAIN_FONT);
        // Display current unit (separately)
        lcd_show_ascii_string(VALUE_PAGE_CURRENT_UNIT_X, VALUE_PAGE_CURRENT_UNIT_Y, "A",
                              VALUE_PAGE_CURRENT_TEXT_COLOR, VALUE_PAGE_CURRENT_BG_COLOR, VALUE_PAGE_UNIT_FONT);
    }
}

/**
 * @brief Display power value on value page
 * @param power_mw Power value (mW)
 */
static void display_power_value_on_page(float power_mw)
{
    static uint8_t last_unit_mode = 0; // 0: mW, 1: W
    static char last_buffer[VALUE_PAGE_POWER_MAX_CHARS + 1] = {0};
    char buffer[VALUE_PAGE_POWER_MAX_CHARS + 1];
    uint8_t current_unit_mode = (power_mw >= 1000.0f) ? 1 : 0;

    // Determine unit mode - per requirements: <1W show xxx.xmW, ≥1W show x.xxxW
    if (power_mw < 1000.0f)
    {
        // Less than 1W (1000mW): display mW unit, format: xxx.xmW
        // Round value to one decimal place
        int value = (int)(power_mw * 10.0f + 0.5f);

        // Limit max value 9999 (999.9mW)
        if (value > 9999)
        {
            value = 9999;
        }

        // Format as xxx.x
        snprintf(buffer, sizeof(buffer), "%03d.%d", value / 10, value % 10);

        // Clear old display area if unit mode changed or value changed
        if (current_unit_mode != last_unit_mode || strcmp(buffer, last_buffer) != 0)
        {
            // Clear entire numeric display area (including possible leftover characters)
            int16_t clear_x1 = VALUE_PAGE_POWER_X;
            int16_t clear_y1 = VALUE_PAGE_POWER_Y;
            int16_t clear_x2 = VALUE_PAGE_POWER_X + VALUE_PAGE_POWER_MAX_CHARS * VALUE_PAGE_MAIN_FONT_WIDTH;
            int16_t clear_y2 = VALUE_PAGE_POWER_Y + VALUE_PAGE_MAIN_FONT_HEIGHT;

            // Ensure within screen bounds
            if (clear_x1 < 0)
            {
                clear_x1 = 0;
            }

            if (clear_x2 > 479)
            {
                clear_x2 = 479;
            }

            if (clear_y1 < 0)
            {
                clear_y1 = 0;
            }

            if (clear_y2 > 319)
            {
                clear_y2 = 319;
            }

            lcd_fill_rectangle(clear_x1, clear_y1, clear_x2, clear_y2, VALUE_PAGE_POWER_BG_COLOR);
            // Clear unit area - based on actual unit display position
            // mW mode: unit area needs to clear "mW" or possible "W" areas
            clear_x1 = VALUE_PAGE_POWER_UNIT_X;
            clear_y1 = VALUE_PAGE_POWER_UNIT_Y;
            clear_x2 = VALUE_PAGE_POWER_UNIT_X + 2 * VALUE_PAGE_UNIT_FONT_WIDTH; // "W" width
            clear_y2 = VALUE_PAGE_POWER_UNIT_Y + VALUE_PAGE_UNIT_FONT_HEIGHT;
            lcd_fill_rectangle(clear_x1, clear_y1, clear_x2, clear_y2, VALUE_PAGE_POWER_BG_COLOR);
            clear_x1 = VALUE_PAGE_POWER_UNIT_X;
            clear_y1 = VALUE_PAGE_POWER_UNIT_Y;
            clear_x2 = VALUE_PAGE_POWER_UNIT_X + 3 * VALUE_PAGE_UNIT_FONT_WIDTH; // "mW" width
            clear_y2 = VALUE_PAGE_POWER_UNIT_Y + VALUE_PAGE_UNIT_FONT_HEIGHT;
            lcd_fill_rectangle(clear_x1, clear_y1, clear_x2, clear_y2, VALUE_PAGE_POWER_BG_COLOR);
            last_unit_mode = current_unit_mode;
            strcpy(last_buffer, buffer);
        }

        // Display power value (without unit)
        lcd_show_ascii_string(VALUE_PAGE_POWER_X, VALUE_PAGE_POWER_Y, buffer,
                              VALUE_PAGE_POWER_TEXT_COLOR, VALUE_PAGE_POWER_BG_COLOR, VALUE_PAGE_MAIN_FONT);
        // Display power unit (separately)
        lcd_show_ascii_string(VALUE_PAGE_POWER_UNIT_X, VALUE_PAGE_POWER_UNIT_Y, "mW",
                              VALUE_PAGE_POWER_TEXT_COLOR, VALUE_PAGE_POWER_BG_COLOR, VALUE_PAGE_UNIT_FONT);
    }
    else
    {
        // 1W and above (1000mW): display W unit, format: x.xxxW
        float power_w = power_mw / 1000.0f;

        // Ensure display format x.xxx
        if (power_w < 10.0f)
        {
            // 1-9.999W, show three decimal places
            int value = (int)(power_w * 1000.0f + 0.5f);
            snprintf(buffer, sizeof(buffer), "%d.%03d", value / 1000, value % 1000);
        }
        else
        {
            // Above 10W, show two decimal places
            snprintf(buffer, sizeof(buffer), "%.2f", power_w);
        }

        // Clear old display area if unit mode changed or value changed
        if (current_unit_mode != last_unit_mode || strcmp(buffer, last_buffer) != 0)
        {
            // Clear entire numeric display area (including possible leftover characters)
            int16_t clear_x1 = VALUE_PAGE_POWER_X;
            int16_t clear_y1 = VALUE_PAGE_POWER_Y;
            int16_t clear_x2 = VALUE_PAGE_POWER_X + VALUE_PAGE_POWER_MAX_CHARS * VALUE_PAGE_MAIN_FONT_WIDTH;
            int16_t clear_y2 = VALUE_PAGE_POWER_Y + VALUE_PAGE_MAIN_FONT_HEIGHT;

            // Ensure within screen bounds
            if (clear_x1 < 0)
            {
                clear_x1 = 0;
            }

            if (clear_x2 > 479)
            {
                clear_x2 = 479;
            }

            if (clear_y1 < 0)
            {
                clear_y1 = 0;
            }

            if (clear_y2 > 319)
            {
                clear_y2 = 319;
            }

            lcd_fill_rectangle(clear_x1, clear_y1, clear_x2, clear_y2, VALUE_PAGE_POWER_BG_COLOR);
            // Clear unit area - based on actual unit display position
            // W mode: unit area needs to clear "W" or possible "mW" areas
            clear_x1 = VALUE_PAGE_POWER_UNIT_X;
            clear_y1 = VALUE_PAGE_POWER_UNIT_Y;
            clear_x2 = VALUE_PAGE_POWER_UNIT_X + 3 * VALUE_PAGE_UNIT_FONT_WIDTH; // "mW" width
            clear_y2 = VALUE_PAGE_POWER_UNIT_Y + VALUE_PAGE_UNIT_FONT_HEIGHT;
            lcd_fill_rectangle(clear_x1, clear_y1, clear_x2, clear_y2, VALUE_PAGE_POWER_BG_COLOR);
            clear_x1 = VALUE_PAGE_POWER_UNIT_X;
            clear_y1 = VALUE_PAGE_POWER_UNIT_Y;
            clear_x2 = VALUE_PAGE_POWER_UNIT_X + 2 * VALUE_PAGE_UNIT_FONT_WIDTH; // "W" width
            clear_y2 = VALUE_PAGE_POWER_UNIT_Y + VALUE_PAGE_UNIT_FONT_HEIGHT;
            lcd_fill_rectangle(clear_x1, clear_y1, clear_x2, clear_y2, VALUE_PAGE_POWER_BG_COLOR);
            last_unit_mode = current_unit_mode;
            strcpy(last_buffer, buffer);
        }

        // Display power value (without unit)
        lcd_show_ascii_string(VALUE_PAGE_POWER_X, VALUE_PAGE_POWER_Y, buffer,
                              VALUE_PAGE_POWER_TEXT_COLOR, VALUE_PAGE_POWER_BG_COLOR, VALUE_PAGE_MAIN_FONT);
        // Display power unit (separately)
        lcd_show_ascii_string(VALUE_PAGE_POWER_UNIT_X, VALUE_PAGE_POWER_UNIT_Y, "W",
                              VALUE_PAGE_POWER_TEXT_COLOR, VALUE_PAGE_POWER_BG_COLOR, VALUE_PAGE_UNIT_FONT);
    }
}

/**
 * @brief Update value page display
 * @param voltage Voltage value (V)
 * @param current Current value (mA)
 * @param power Power value (mW)
 */
static void update_value_page(float voltage, float current, float power)
{
    static uint32_t last_update_time = 0;
    uint32_t current_time = xTaskGetTickCount() * portTICK_PERIOD_MS;

    // Control refresh rate
    if (current_time - last_update_time < VALUE_PAGE_UPDATE_INTERVAL_MS)
    {
        return;
    }

    last_update_time = current_time;
    // Update global variables
    g_current_voltage = voltage;
    g_current_current = current;
    g_current_power = power;
    // Display three values
    display_voltage_value_on_page(voltage);
    display_current_value_on_page(current);
    display_power_value_on_page(power);
}

/**
 * @brief Show value page
 */
static void show_value_page(void)
{
    static uint8_t initialized = 0;
    static ina226_t received_ina226_data;

    // Initialize value page
    if (!initialized)
    {
        // Initialization code here if needed
        initialized = 1;
    }

    // Get voltage/current/power data from message queue
    if (xQueueReceive(ina226_value_handle, &received_ina226_data, 0) == pdPASS)
    {
        float voltage_v = received_ina226_data.BusVoltage;
        float current_ma = received_ina226_data.Current; // Unit is mA
        float power_mw = received_ina226_data.Power;     // Unit is mW
        // Update value display
        update_value_page(voltage_v, current_ma, power_mw);
    }
}


/* ============================
   FUNCTION PAGE FUNCTIONS
============================ */

/**
 * @brief 显示DMA输出状态图标
 */
static void display_dma_output_state(void)
{
    static uint8_t last_dma_output_state = 0xFF; // 初始化为无效值，确保第一次显示

    // 只有当状态发生变化时才更新显示
    if (g_function_page_need_refresh || last_dma_output_state != sdi02.dma_output_state)
    {
        //        // 先清除两个图标区域的旧内容
        //        lcd_fill_rectangle(DMA_STATE_OPEN_X1, DMA_STATE_OPEN_Y1,
        //                           DMA_STATE_OPEN_X1 + DMA_STATE_ICON_WIDTH,
        //                           DMA_STATE_OPEN_Y1 + DMA_STATE_ICON_HEIGHT,
        //                           LCD_COLOR_BLACK);
        //
        //        lcd_fill_rectangle(DMA_STATE_CLOSE_X2, DMA_STATE_CLOSE_Y2,
        //                           DMA_STATE_CLOSE_X2 + DMA_STATE_ICON_WIDTH,
        //                           DMA_STATE_CLOSE_Y2 + DMA_STATE_ICON_HEIGHT,
        //                           LCD_COLOR_BLACK);

        // 根据状态显示图标
        if (sdi02.dma_output_state == 0)
        {
            // 状态0：OPEN在位置1，CLOSE在位置2
            lcd_show_flash_img(DMA_STATE_OPEN_X1, DMA_STATE_OPEN_Y1,
                               DMA_STATE_ICON_WIDTH, DMA_STATE_ICON_HEIGHT,
                               CLOSE_ICON);
            lcd_show_flash_img(DMA_STATE_CLOSE_X2, DMA_STATE_CLOSE_Y2,
                               DMA_STATE_ICON_WIDTH, DMA_STATE_ICON_HEIGHT,
                               OPEN_ICON);
        }
        else if (sdi02.dma_output_state == 1)
        {
            // 状态1：CLOSE在位置1，OPEN在位置2
            lcd_show_flash_img(DMA_STATE_OPEN_X1, DMA_STATE_OPEN_Y1,
                               DMA_STATE_ICON_WIDTH, DMA_STATE_ICON_HEIGHT,
                               OPEN_ICON);
            lcd_show_flash_img(DMA_STATE_CLOSE_X2, DMA_STATE_CLOSE_Y2,
                               DMA_STATE_ICON_WIDTH, DMA_STATE_ICON_HEIGHT,
                               CLOSE_ICON);
        }

        last_dma_output_state = sdi02.dma_output_state;
    }
}

/**
 * @brief 显示固定电流值20A
 */
static void display_dma_current(void)
{
    static uint8_t last_displayed = 0; // 记录是否已经显示过

    // 如果页面需要刷新或者尚未显示过，则显示电流值
    if (g_function_page_need_refresh || !last_displayed)
    {
        // 清除显示区域
        lcd_fill_rectangle(DMA_CURRENT_X, DMA_CURRENT_Y,
                           DMA_CURRENT_X + 50, // 估算宽度，"20A"大约30像素宽
                           DMA_CURRENT_Y + DMA_CURRENT_FONT_HEIGHT,
                           DMA_CURRENT_BG_COLOR);
        // 显示固定电流值"20A"
        lcd_show_ascii_string(DMA_CURRENT_X, DMA_CURRENT_Y, "20A",
                              DMA_CURRENT_TEXT_COLOR, DMA_CURRENT_BG_COLOR,
                              DMA_CURRENT_FONT);
        last_displayed = 1;
    }
}

/**
 * @brief 根据DMA输出电平显示对应电压值
 */
static void display_dma_voltage(void)
{
    static uint8_t last_dma_output_level = 0xFF; // 初始化为无效值
    static char last_voltage_text[16] = {0};      // 存储上次显示的电压文本

    // 检查是否需要更新显示
    if (g_function_page_need_refresh || last_dma_output_level != sdi02.dma_output_level)
    {
        char voltage_text[16];

        // 根据输出电平设置对应的电压值
        switch (sdi02.dma_output_level)
        {
        case LEVEL_1:
            snprintf(voltage_text, sizeof(voltage_text), "1.2V");
            break;

        case LEVEL_2:
            snprintf(voltage_text, sizeof(voltage_text), "1.8V");
            break;

        case LEVEL_3:
            snprintf(voltage_text, sizeof(voltage_text), "3.3V");
            break;

        case LEVEL_4:
            snprintf(voltage_text, sizeof(voltage_text), "4.2V");
            break;

        default:
            // 默认显示"1.2V"
            snprintf(voltage_text, sizeof(voltage_text), "1.2V");
            break;
        }

        // 只有当电压文本发生变化时才更新显示
        if (g_function_page_need_refresh || strcmp(voltage_text, last_voltage_text) != 0)
        {
            // 清除显示区域
            lcd_fill_rectangle(DMA_VOLTAGE_X, DMA_VOLTAGE_Y,
                               DMA_VOLTAGE_X + 50, // 估算宽度
                               DMA_VOLTAGE_Y + DMA_VOLTAGE_FONT_HEIGHT,
                               DMA_VOLTAGE_BG_COLOR);
            // 显示电压值
            lcd_show_ascii_string(DMA_VOLTAGE_X, DMA_VOLTAGE_Y, voltage_text,
                                  DMA_VOLTAGE_TEXT_COLOR, DMA_VOLTAGE_BG_COLOR,
                                  DMA_VOLTAGE_FONT);
            // 保存当前显示的电压文本
            strcpy(last_voltage_text, voltage_text);
        }

        last_dma_output_level = sdi02.dma_output_level;
    }
}

/**
 * @brief Display voltage value on function page with appropriate format
 * @param voltage Voltage value (V)
 * @param is_diode_mode Whether in diode test mode
 */
static void display_voltage_on_function_page(float voltage, uint8_t is_diode_mode)
{
    static float last_voltage = -1.0f;
    static uint8_t last_is_diode_mode = 0;
    static char last_buffer[FUNCTION_VOLTAGE_MAX_CHARS + 1] = {0};
    char buffer[FUNCTION_VOLTAGE_MAX_CHARS + 1];

    // 如果标志位被设置，重置上次显示的值，强制刷新
    if (g_function_page_need_refresh)
    {
        last_voltage = -1.0f;
        last_is_diode_mode = 0;
        memset(last_buffer, 0, sizeof(last_buffer));
    }

    // Format voltage based on mode
    if (is_diode_mode)
    {
        // Diode mode: display x.xxxV format
        if (voltage < 2.8f)
        {
            // Less than 10V: show three decimal places
            snprintf(buffer, sizeof(buffer), "%.3fV", voltage);
        }
        else
        {
            // 10V and above: show two decimal places
            snprintf(buffer, sizeof(buffer), "OPEN ");
        }
    }
    else
    {
        // Voltage mode: display xx.xxV format
        snprintf(buffer, sizeof(buffer), "%.2fV", voltage);
    }

    // Only update display if value or mode changed or need refresh
    if (g_function_page_need_refresh ||
            fabs(voltage - last_voltage) > 0.001f ||
            is_diode_mode != last_is_diode_mode ||
            strcmp(buffer, last_buffer) != 0)
    {
        // Calculate clear area
        int16_t clear_x1 = FUNCTION_VOLTAGE_X - (FUNCTION_VOLTAGE_MAX_CHARS * FUNCTION_VOLTAGE_FONT_WIDTH / 2);
        int16_t clear_y1 = FUNCTION_VOLTAGE_Y;
        int16_t clear_x2 = clear_x1 + FUNCTION_VOLTAGE_MAX_CHARS * FUNCTION_VOLTAGE_FONT_WIDTH;
        int16_t clear_y2 = clear_y1 + FUNCTION_VOLTAGE_FONT_HEIGHT;

        // Ensure within screen bounds
        if (clear_x1 < 0)
        {
            clear_x1 = 0;
        }

        if (clear_x2 > 479)
        {
            clear_x2 = 479;
        }

        if (clear_y1 < 0)
        {
            clear_y1 = 0;
        }

        if (clear_y2 > 319)
        {
            clear_y2 = 319;
        }

        // Clear previous display
        lcd_fill_rectangle(clear_x1, clear_y1, clear_x2, clear_y2, FUNCTION_VOLTAGE_BG_COLOR);
        // Calculate text position (centered)
        uint8_t text_len = strlen(buffer);
        int16_t text_x = FUNCTION_VOLTAGE_X - (text_len * FUNCTION_VOLTAGE_FONT_WIDTH / 2);
        int16_t text_y = FUNCTION_VOLTAGE_Y;
        // Display voltage value
        lcd_show_ascii_string(text_x, text_y, buffer,
                              FUNCTION_VOLTAGE_TEXT_COLOR, FUNCTION_VOLTAGE_BG_COLOR, FUNCTION_VOLTAGE_FONT);
        // Update last values
        last_voltage = voltage;
        last_is_diode_mode = is_diode_mode;
        strcpy(last_buffer, buffer);
    }
}

/**
 * @brief Display function icon based on current test function
 * @param test_function Current test function (TEST_DIODE or TEST_VOLTAGE)
 */
static void display_function_icon(test_function_e test_function)
{
    static test_function_e last_test_function = TEST_DIODE;

    // 如果标志位被设置或者测试函数发生变化，则重新绘制图标
    if (g_function_page_need_refresh || test_function != last_test_function)
    {
        // Clear icon area
        //        lcd_fill_rectangle(FUNCTION_ICON_X, FUNCTION_ICON_Y,
        //                           FUNCTION_ICON_X + FUNCTION_ICON_WIDTH,
        //                           FUNCTION_ICON_Y + FUNCTION_ICON_HEIGHT,
        //                           LCD_COLOR_BLACK);

        // Display appropriate icon
        if (test_function == TEST_DIODE)
        {
            lcd_show_flash_img(FUNCTION_ICON_X, FUNCTION_ICON_Y,
                               FUNCTION_ICON_WIDTH, FUNCTION_ICON_HEIGHT,
                               DIODE_ICON);
        }
        else if (test_function == TEST_VOLTAGE)
        {
            lcd_show_flash_img(FUNCTION_ICON_X, FUNCTION_ICON_Y,
                               FUNCTION_ICON_WIDTH, FUNCTION_ICON_HEIGHT,
                               VOLTAGE_ICON);
        }

        last_test_function = test_function;
    }
}

/**
 * @brief Show function page with icon and voltage display
 */
static void show_function_page(void)
{
    static uint32_t last_update_time = 0;
    uint32_t current_time = xTaskGetTickCount() * portTICK_PERIOD_MS;

    // 如果需要立即刷新，则重置更新时间，强制立即刷新
    if (g_function_page_need_refresh)
    {
        last_update_time = 0;
    }

    // 控制刷新频率，避免过于频繁的更新
    if (current_time - last_update_time < FUNCTION_PAGE_UPDATE_INTERVAL_MS && !g_function_page_need_refresh)
    {
        return;
    }

    last_update_time = current_time;
    // 显示功能图标和测试电压值
    display_function_icon(sdi02.test_function);
    // 获取测试模式和电压值
    float voltage;
    uint8_t is_diode_mode = 0;

    if (sdi02.test_function == TEST_DIODE)
    {
        voltage = sdi02.voltage.test_diode;
        is_diode_mode = 1;
    }
    else if (sdi02.test_function == TEST_VOLTAGE)
    {
        voltage = sdi02.voltage.test_voltag;
        is_diode_mode = 0;
    }
    else
    {
        // Default to diode mode if unknown
        voltage = sdi02.voltage.test_diode;
        is_diode_mode = 1;
    }

    // 显示测试电压值
    display_voltage_on_function_page(voltage, is_diode_mode);
    // 新增：显示DMA输出状态
    display_dma_output_state();
    // 新增：显示固定电流值20A
    display_dma_current();
    // 新增：显示DMA输出电压值
    display_dma_voltage();
    // 刷新完成后，清除标志位
    g_function_page_need_refresh = false;
}


/* ============================
   USB TYPE-C PAGE FUNCTIONS
============================ */

/**
 * @brief 格式化电压显示字符串
 * @param voltage 电压值
 * @param buffer 输出缓冲区
 * @param buffer_size 缓冲区大小
 */
static void format_voltage_string_usb(float voltage, char *buffer, size_t buffer_size)
{
    if (voltage >= 10.0f)
    {
        // 10V及以上：显示xx.xxV格式
        snprintf(buffer, buffer_size, "%.2fV", voltage);
    }
    else
    {
        // 10V以下：显示x.xxxV格式
        snprintf(buffer, buffer_size, "%.3fV", voltage);
    }
}

/**
 * @brief 格式化电流显示字符串
 * @param current 电流值（单位：A）
 * @param buffer 输出缓冲区
 * @param buffer_size 缓冲区大小
 */
static void format_current_string_usb(float current, char *buffer, size_t buffer_size)
{
    if (current >= 10.0f)
    {
        // 10A及以上：显示xx.xxA格式
        snprintf(buffer, buffer_size, "%.2fA", current);
    }
    else
    {
        // 10A以下：显示x.xxxA格式
        snprintf(buffer, buffer_size, "%.3fA", current);
    }
}

/**
 * @brief 显示一个电压值在指定位置
 * @param x X坐标
 * @param y Y坐标
 * @param value 电压值
 * @param is_active 是否激活显示
 * @param last_value 上次显示的值（用于判断是否需要更新）
 * @param last_active 上次激活状态（用于判断是否需要更新）
 * @param force_refresh 强制刷新标志
 * @return 是否需要更新显示（1需要，0不需要）
 */
static uint8_t display_voltage_value(int16_t x, int16_t y, float value, uint8_t is_active, 
                                     float *last_value, uint8_t *last_active, uint8_t force_refresh)
{
    static char last_buffer[16][16] = {{0}};  // 存储上次显示的文本
    
    // 确定使用哪个缓冲区（基于坐标的简单哈希）
    uint8_t buffer_idx = ((x >> 2) + (y >> 2)) % 16;
    
    // 计算显示值
    float display_value = is_active ? value : 0.0f;
    
    // 格式化显示文本
    char display_text[16];
    format_voltage_string_usb(display_value, display_text, sizeof(display_text));
    
    // 检查是否需要更新显示
    uint8_t need_update = 0;
    
    // 如果强制刷新、激活状态变化或值变化，需要更新
    if (force_refresh || 
        *last_active != is_active || 
        fabs(*last_value - display_value) > 0.001f ||
        strcmp(last_buffer[buffer_idx], display_text) != 0)
    {
        need_update = 1;
        
        // 清除显示区域
        lcd_fill_rectangle(x, y, 
                           x + USB_VALUE_WIDTH, 
                           y + USB_VALUE_HEIGHT,
                           USB_TYPEC_BG_COLOR);
        
        // 选择颜色
        uint16_t color = is_active ? USB_TYPEC_VALUE_COLOR : USB_TYPEC_VALUE_COLOR_INACTIVE;
        
        // 显示数值
        lcd_show_ascii_string(x, y, display_text,
                              color, USB_TYPEC_BG_COLOR,
                              USB_TYPEC_FONT);
        
        // 更新记录值
        *last_value = display_value;
        *last_active = is_active;
        strcpy(last_buffer[buffer_idx], display_text);
    }
    
    return need_update;
}

/**
 * @brief 显示一个电流值在指定位置
 * @param x X坐标
 * @param y Y坐标
 * @param value 电流值（单位：A）
 * @param is_active 是否激活显示
 * @param last_value 上次显示的值（用于判断是否需要更新）
 * @param last_active 上次激活状态（用于判断是否需要更新）
 * @param force_refresh 强制刷新标志
 * @return 是否需要更新显示（1需要，0不需要）
 */
static uint8_t display_current_value(int16_t x, int16_t y, float value, uint8_t is_active, 
                                     float *last_value, uint8_t *last_active, uint8_t force_refresh)
{
    static char last_buffer[16][16] = {{0}};  // 存储上次显示的文本
    
    // 确定使用哪个缓冲区（基于坐标的简单哈希）
    uint8_t buffer_idx = ((x >> 2) + (y >> 2)) % 16;
    
    // 计算显示值
    float display_value = is_active ? value : 0.0f;
    
    // 格式化显示文本
    char display_text[16];
    format_current_string_usb(display_value, display_text, sizeof(display_text));
    
    // 检查是否需要更新显示
    uint8_t need_update = 0;
    
    // 如果强制刷新、激活状态变化或值变化，需要更新
    if (force_refresh || 
        *last_active != is_active || 
        fabs(*last_value - display_value) > 0.001f ||
        strcmp(last_buffer[buffer_idx], display_text) != 0)
    {
        need_update = 1;
        
        // 清除显示区域
        lcd_fill_rectangle(x, y, 
                           x + USB_VALUE_WIDTH, 
                           y + USB_VALUE_HEIGHT,
                           USB_TYPEC_BG_COLOR);
        
        // 选择颜色
        uint16_t color = is_active ? USB_TYPEC_VALUE_COLOR : USB_TYPEC_VALUE_COLOR_INACTIVE;
        
        // 显示数值
        lcd_show_ascii_string(x, y, display_text,
                              color, USB_TYPEC_BG_COLOR,
                              USB_TYPEC_FONT);
        
        // 更新记录值
        *last_value = display_value;
        *last_active = is_active;
        strcpy(last_buffer[buffer_idx], display_text);
    }
    
    return need_update;
}

/**
 * @brief 显示USB Type-C页面
 */
static void show_usb_typec_page(void)
{
    static uint32_t last_update_time = 0;
    static port_state_e last_port_state = 0xFF;  // 初始化为无效值，确保第一次刷新
    
    // 存储Type-C区域的上次显示状态
    static float last_typec_dp_value = -1.0f;
    static float last_typec_dm_value = -1.0f;
    static float last_typec_vtg_value = -1.0f;
    static float last_typec_cc1_value = -1.0f;
    static float last_typec_cc2_value = -1.0f;
    static float last_typec_current_value = -1.0f;
    
    // 存储USB区域的上次显示状态
    static float last_usb_dp_value = -1.0f;
    static float last_usb_dm_value = -1.0f;
    static float last_usb_vtg_value = -1.0f;
    static float last_usb_current_value = -1.0f;
    
    // 存储Type-C区域的激活状态
    static uint8_t last_typec_dp_active = 0xFF;
    static uint8_t last_typec_dm_active = 0xFF;
    static uint8_t last_typec_vtg_active = 0xFF;
    static uint8_t last_typec_cc1_active = 0xFF;
    static uint8_t last_typec_cc2_active = 0xFF;
    static uint8_t last_typec_current_active = 0xFF;
    
    // 存储USB区域的激活状态
    static uint8_t last_usb_dp_active = 0xFF;
    static uint8_t last_usb_dm_active = 0xFF;
    static uint8_t last_usb_vtg_active = 0xFF;
    static uint8_t last_usb_current_active = 0xFF;
    
    uint32_t current_time = xTaskGetTickCount() * portTICK_PERIOD_MS;
    
    // 如果页面需要刷新，则重置更新时间，确保立即刷新
    if (g_usb_typec_page_need_refresh)
    {
        last_update_time = 0;
        last_port_state = 0xFF;  // 重置为无效值
        
        // 重置所有记录值，强制重新绘制
        last_typec_dp_value = -1.0f;
        last_typec_dm_value = -1.0f;
        last_typec_vtg_value = -1.0f;
        last_typec_cc1_value = -1.0f;
        last_typec_cc2_value = -1.0f;
        last_typec_current_value = -1.0f;
        last_usb_dp_value = -1.0f;
        last_usb_dm_value = -1.0f;
        last_usb_vtg_value = -1.0f;
        last_usb_current_value = -1.0f;
        
        last_typec_dp_active = 0xFF;
        last_typec_dm_active = 0xFF;
        last_typec_vtg_active = 0xFF;
        last_typec_cc1_active = 0xFF;
        last_typec_cc2_active = 0xFF;
        last_typec_current_active = 0xFF;
        last_usb_dp_active = 0xFF;
        last_usb_dm_active = 0xFF;
        last_usb_vtg_active = 0xFF;
        last_usb_current_active = 0xFF;
    }
    
    // 控制刷新频率，但如果需要强制刷新则不等待
    if (current_time - last_update_time < USB_TYPEC_UPDATE_INTERVAL_MS && 
        !g_usb_typec_page_need_refresh && 
        last_port_state == sdi02.port_state)
    {
        return;
    }
    
    last_update_time = current_time;
    
    // 根据端口状态确定每个区域的激活状态
    uint8_t typec_dp_active = 0;
    uint8_t typec_dm_active = 0;
    uint8_t typec_vtg_active = 0;
    uint8_t typec_cc1_active = 0;
    uint8_t typec_cc2_active = 0;
    uint8_t typec_current_active = 0;
    
    uint8_t usb_dp_active = 0;
    uint8_t usb_dm_active = 0;
    uint8_t usb_vtg_active = 0;
    uint8_t usb_current_active = 0;
    
    switch (sdi02.port_state)
    {
        case PORT_NOT_EXIST:
            // 无端口：上下两个区域都显示0
            // Type-C区域：不激活，显示0
            // USB区域：不激活，显示0
            break;
            
        case USB_PORT:
            // USB端口：Type-C区域显示0，USB区域显示实际值
            // Type-C区域：不激活，显示0
            // USB区域：激活，显示实际值
            usb_dp_active = 1;
            usb_dm_active = 1;
            usb_vtg_active = 1;
            usb_current_active = 1;
            break;
            
        case TYPE_C_PORT:
            // Type-C端口：Type-C区域显示实际值，USB区域显示0
            // Type-C区域：激活，显示实际值
            typec_dp_active = 1;
            typec_dm_active = 1;
            typec_vtg_active = 1;
            typec_cc1_active = 1;
            typec_cc2_active = 1;
            typec_current_active = 1;
            // USB区域：不激活，显示0
            break;
            
        default:
            // 未知状态：两个区域都显示0
            break;
    }
    
    // 显示上半部分：Type-C端口信息
    // 注意：DP和DM电压值都来自typec_dp和typec_dm，无论端口类型
    display_voltage_value(TYPEC_DP_X, TYPEC_DP_Y, 
                          sdi02.voltage.typec_dp, typec_dp_active,
                          &last_typec_dp_value, &last_typec_dp_active,
                          g_usb_typec_page_need_refresh);
    
    display_voltage_value(TYPEC_DM_X, TYPEC_DM_Y, 
                          sdi02.voltage.typec_dm, typec_dm_active,
                          &last_typec_dm_value, &last_typec_dm_active,
                          g_usb_typec_page_need_refresh);
    
    display_voltage_value(TYPEC_VTG_X, TYPEC_VTG_Y, 
                          sdi02.voltage.typec_vtg, typec_vtg_active,
                          &last_typec_vtg_value, &last_typec_vtg_active,
                          g_usb_typec_page_need_refresh);
    
    display_voltage_value(TYPEC_CC1_X, TYPEC_CC1_Y, 
                          sdi02.voltage.typec_cc1, typec_cc1_active,
                          &last_typec_cc1_value, &last_typec_cc1_active,
                          g_usb_typec_page_need_refresh);
    
    display_voltage_value(TYPEC_CC2_X, TYPEC_CC2_Y, 
                          sdi02.voltage.typec_cc2, typec_cc2_active,
                          &last_typec_cc2_value, &last_typec_cc2_active,
                          g_usb_typec_page_need_refresh);
    
    display_current_value(TYPEC_CURRENT_X, TYPEC_CURRENT_Y, 
                          sdi02.current.type_c, typec_current_active,
                          &last_typec_current_value, &last_typec_current_active,
                          g_usb_typec_page_need_refresh);
    
    // 显示下半部分：USB端口信息
    // 注意：DP和DM电压值都来自typec_dp和typec_dm，无论端口类型
    display_voltage_value(USB_DP_X, USB_DP_Y, 
                          sdi02.voltage.typec_dp, usb_dp_active,
                          &last_usb_dp_value, &last_usb_dp_active,
                          g_usb_typec_page_need_refresh);
    
    display_voltage_value(USB_DM_X, USB_DM_Y, 
                          sdi02.voltage.typec_dm, usb_dm_active,
                          &last_usb_dm_value, &last_usb_dm_active,
                          g_usb_typec_page_need_refresh);
    
    display_voltage_value(USB_VTG_X, USB_VTG_Y, 
                          sdi02.voltage.usba_vtg, usb_vtg_active,
                          &last_usb_vtg_value, &last_usb_vtg_active,
                          g_usb_typec_page_need_refresh);
    
    display_current_value(USB_CURRENT_X, USB_CURRENT_Y, 
                          sdi02.current.usb, usb_current_active,
                          &last_usb_current_value, &last_usb_current_active,
                          g_usb_typec_page_need_refresh);
    
    // 记录当前端口状态，用于下次比较
    last_port_state = sdi02.port_state;
    
    // 清除刷新标志
    g_usb_typec_page_need_refresh = false;
}
/* ============================
   PERFORMANCE MONITORING
============================ */

/**
 * @brief Initialize performance statistics
 */
static void init_perf_stats(void)
{
    memset(&g_perf, 0, sizeof(g_perf));
    g_perf.last_fps_time = xTaskGetTickCount();
    g_perf.last_cpu_time = xTaskGetTickCount();
    g_perf.current_fps = 0.0f;
    g_perf.cpu_usage = 0.0f;
}

/**
 * @brief Update performance statistics
 */
static void update_perf_stats(void)
{
    uint32_t current_time = xTaskGetTickCount();
    // Update FPS
    g_perf.frame_count++;

    // Update FPS every second (only shown in debug mode)
    if (current_time - g_perf.last_fps_time >= 1000)
    {
        uint32_t time_diff = current_time - g_perf.last_fps_time;
        g_perf.current_fps = (float)g_perf.frame_count * 1000.0f / (float)time_diff;
        g_perf.frame_count = 0;
        g_perf.last_fps_time = current_time;
#if ENABLE_DEBUG_INFO
        // Update FPS display
        char buffer[32];
        snprintf(buffer, sizeof(buffer), "FPS:%.1f CPU:%.1f%%", g_perf.current_fps, g_perf.cpu_usage);
        lcd_fill_rectangle(DEBUG_FPS_X - 2, DEBUG_FPS_Y - 8, DEBUG_FPS_X + 120, DEBUG_FPS_Y + 8, LCD_COLOR_BLACK);
        lcd_show_ascii_string(DEBUG_FPS_X, DEBUG_FPS_Y, buffer, LCD_COLOR_GREEN, LCD_COLOR_BLACK, CURVE_SCALE_FONT);
#endif
    }

    // Update CPU (every 5 seconds)
    if (current_time - g_perf.last_cpu_time >= 5000)
    {
        uint32_t total_ticks = (current_time - g_perf.last_cpu_time) * configTICK_RATE_HZ / 1000;

        if (total_ticks > 0)
        {
            float idle_percent = (float)g_perf.idle_counter * 100.0f / (float)total_ticks;
            g_perf.cpu_usage = 100.0f - idle_percent;

            // Limit CPU usage to 0-100% range
            if (g_perf.cpu_usage < 0.0f)
            {
                g_perf.cpu_usage = 0.0f;
            }

            if (g_perf.cpu_usage > 100.0f)
            {
                g_perf.cpu_usage = 100.0f;
            }
        }

        g_perf.idle_counter = 0;
        g_perf.last_cpu_time = current_time;
#if ENABLE_DEBUG_INFO
        // Update CPU display
        char buffer[32];
        snprintf(buffer, sizeof(buffer), "FPS:%.1f CPU:%.1f%%", g_perf.current_fps, g_perf.cpu_usage);
        lcd_fill_rectangle(DEBUG_FPS_X - 2, DEBUG_FPS_Y - 8, DEBUG_FPS_X + 120, DEBUG_FPS_Y + 8, LCD_COLOR_BLACK);
        lcd_show_ascii_string(DEBUG_FPS_X, DEBUG_FPS_Y, buffer, LCD_COLOR_GREEN, LCD_COLOR_BLACK, CURVE_SCALE_FONT);
#endif
    }
    else
    {
        g_perf.idle_counter++;
    }
}


/* ============================
   PAGE MANAGEMENT
============================ */

/**
 * @brief Page display sequence control
 */
static void show_page(void)
{
    static uint8_t show_step = 0;
    static uint16_t show_time = 0;
    static page_e last_page = 0;

    switch (show_step)
    {
    case 0:

        /* Show logo */
        if (show_time == 0)
        {
            lcd_show_flash_img(71, 130, 338, 59, LOGO_ICON);
            lcd_show_flash_img(71, 130, 338, 59, LOGO_ICON);
        }

        if (show_time >= 400)
        {
            show_time = 0;
            show_step++;
            break;
        }

        show_time++;
        break;

    case 1:
        /* Show navbar */
        lcd_show_flash_img(0, 0, 480, 30, NAVBAR_ICON);
        /* Show value page */
        lcd_show_flash_img(0, 30, 480, 290, VALUE_PAGE);
        sdi02.page = VALUE_PAGE;
        last_page = sdi02.page;
        show_step++;
        break;

    case 2:
        if (last_page != sdi02.page)
        {
            g_page_changed = true;
            lcd_show_flash_img(0, 30, 480, 290, sdi02.page);
            show_step++;
            break;
        }

        break;

    case 3:
        if (sdi02.page == CURVE_PAGE)
        {
            // Reset chart initialization when switching to curve page
            g_voltage_chart.initialized = 0;
            g_current_chart.initialized = 0;
        }
        else if (sdi02.page == FUNCTION_PAGE)
        {
            g_function_page_need_refresh = true;
        }
		else if (sdi02.page == USB_TYPEC_PAGE)
            {
                // 设置USB Type-C页面需要立即刷新标志
                g_usb_typec_page_need_refresh = true;
            }

        g_page_changed = false;
        last_page = sdi02.page;
        show_step = 2;
        break;
    }
}

/**
 * @brief LCD handle main function
 */
void lcd_handle(void)
{
    show_page();

    if (!g_page_changed)
        switch (sdi02.page)
        {
        case VALUE_PAGE:
            show_value_page(); // Show value page
            break;

        case CURVE_PAGE:
            show_ina226_curve(); // Show curve page
            break;

        case FUNCTION_PAGE:
            show_function_page(); // Show function page
            break;

        case USB_TYPEC_PAGE:
            show_usb_typec_page(); // Show USB Type-C page
            break;

        default:
            break;
        }
}
