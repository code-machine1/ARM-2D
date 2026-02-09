#ifndef __DI02_H
#define __DI02_H

#define ADC_CHANNEL 10

#include "freertos_app.h"

typedef enum
{
    VALUE_PAGE,     /*480*290*/
    CURVE_PAGE,     /*480*290*/
    FUNCTION_PAGE,  /*480*290*/
    USB_TYPEC_PAGE, /*480*290*/
	
    LOGO_ICON,      /*338*59*/
    NAVBAR_ICON,    /*480*28*/
    DIODE_ICON,     /*169*48*/
    VOLTAGE_ICON,   /*169*48*/
    OPEN_ICON,      /*15*15*/
    CLOSE_ICON,     /*15*15*/
} page_e;

typedef struct
{
    uint16_t AD_Value[ADC_CHANNEL]; //[0] :usba_vtg    //[6] :typec_cc2
    float AD_Voltage[ADC_CHANNEL];  //[1] :usba_dp     //[7] :typec_crt
    float test_voltag;              //[2] :usba_dm     //[8] :test_voltag
    float test_diode;               //[3] :usba_crt    //[9] :test_diode
    float usba_vtg;                 //[4] :typec_vtg   //[10] :typec_dp
    //float usba_dp;                //[5] :typec_dm    //[11] :typec_cc1
    // float usba_dm;
    float typec_vtg;
    float typec_dp;
    float typec_dm;
    float typec_cc1;
    float typec_cc2;

    float ina226;

} voltage_t;

typedef struct
{
    float ina226;
	float type_c;
	float usb;
} current_t;


typedef enum
{
    LEVEL_1,
    LEVEL_2,
    LEVEL_3,
    LEVEL_4,
} dma_output_level_e;

typedef enum
{
    DMA_OUTPUT_CLOSE,
    DMA_OUTPUT_OPEN,
} dma_output_state_e;

typedef enum
{
    TEST_DIODE,
    TEST_VOLTAGE,
} test_function_e;



typedef struct
{
    float ina226;
} power_t;


typedef enum
{
    PORT_NOT_EXIST = 0,
	USB_PORT,
	TYPE_C_PORT,
} port_state_e;


typedef struct
{
    voltage_t voltage;
    current_t current;
    power_t power;
    dma_output_level_e dma_output_level;
	dma_output_state_e dma_output_state;
    page_e page;
	port_state_e port_state;
	test_function_e test_function;
    uint16_t fps;
    uint16_t fps_count;
} DI02_t;

void DI02_Init(DI02_t *this);
extern DI02_t sdi02;

#endif