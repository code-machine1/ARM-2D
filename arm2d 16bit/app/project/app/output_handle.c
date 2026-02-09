#include "output_handle.h"

void dma_output(void)
{
    static dma_output_level_e last_dma_output_level = LEVEL_1;
	static dma_output_state_e last_dma_output_state = DMA_OUTPUT_CLOSE;
	
    if ((last_dma_output_level != sdi02.dma_output_level) && 
		sdi02.dma_output_state == DMA_OUTPUT_OPEN)
    {
        switch (sdi02.dma_output_level)
        {
        case LEVEL_1:
            dac_1_data_set(DAC1_12BIT_RIGHT, 980);
            break;
        case LEVEL_2:
            dac_1_data_set(DAC1_12BIT_RIGHT, 1470);
            break;
        case LEVEL_3:
            dac_1_data_set(DAC1_12BIT_RIGHT, 2696);
            break;
        case LEVEL_4:
            dac_1_data_set(DAC1_12BIT_RIGHT, 3431);
            break;
        default:
            dac_1_data_set(DAC1_12BIT_RIGHT, 0);
            break;
        }
        dac_software_trigger_generate(DAC1_SELECT);
        last_dma_output_level = sdi02.dma_output_level;
    }
 
    if (last_dma_output_state != sdi02.dma_output_state)
	{
		if(sdi02.dma_output_state == DMA_OUTPUT_CLOSE)
		{
		    dac_1_data_set(DAC1_12BIT_RIGHT, 0);
		}
	    last_dma_output_state = sdi02.dma_output_state;
	}
	
	
}

void check_port(void)
{
	static port_state_e last_port_state = 10;
	
    if(sdi02.current.type_c < 1.0f && sdi02.current.usb < 1.0f)
	{ 
		//sdi02.port_state = PORT_NOT_EXIST; 
 
	}
	else if(sdi02.current.type_c >= 1.0f && sdi02.current.usb <  1.0f)
	{
	    sdi02.port_state = TYPE_C_PORT;
	}
	else if(sdi02.current.usb >= 1.0f && sdi02.current.type_c < 1.0f)
	{
	     sdi02.port_state = USB_PORT;
	}
	 
	if(last_port_state != sdi02.port_state)
	{
		if(sdi02.port_state == PORT_NOT_EXIST)
		{
			/* open all port */
		}
		else if(sdi02.port_state == TYPE_C_PORT)
		{
			/* close usb port  */
		}
		else if(sdi02.port_state == USB_PORT)
		{
			/* close type_c port  */
		}
	    last_port_state  = sdi02.port_state;
	}
	
	
}


void output_handle(void)
{
    dma_output();
	check_port();
}
