#include "stm32f4xx_hal.h"
#include "main.h"
#include "DDS_hal.h"

#define AD9850_CLOCK		125000000

#define DDS1_RESET_0()		HAL_GPIO_WritePin(DDS_RST_X_GPIO_Port,DDS_RST_X_Pin,GPIO_PIN_RESET)
#define DDS1_RESET_1()		HAL_GPIO_WritePin(DDS_RST_X_GPIO_Port,DDS_RST_X_Pin,GPIO_PIN_SET)
#define DDS1_FQUP_0()			HAL_GPIO_WritePin(DDS_FQUP_X_GPIO_Port,DDS_FQUP_X_Pin,GPIO_PIN_RESET)
#define DDS1_FQUP_1()			HAL_GPIO_WritePin(DDS_FQUP_X_GPIO_Port,DDS_FQUP_X_Pin,GPIO_PIN_SET)
#define DDS1_WCLK_0()			HAL_GPIO_WritePin(DDS_WCLK_X_GPIO_Port,DDS_WCLK_X_Pin,GPIO_PIN_RESET)
#define DDS1_WCLK_1()			HAL_GPIO_WritePin(DDS_WCLK_X_GPIO_Port,DDS_WCLK_X_Pin,GPIO_PIN_SET)
#define DDS1_DATA_0()			HAL_GPIO_WritePin(DDS_DATA_X_GPIO_Port,DDS_DATA_X_Pin,GPIO_PIN_RESET)
#define DDS1_DATA_1()			HAL_GPIO_WritePin(DDS_DATA_X_GPIO_Port,DDS_DATA_X_Pin,GPIO_PIN_SET)

#define DDS2_RESET_0()		HAL_GPIO_WritePin(DDS_RST_Y_GPIO_Port,DDS_RST_Y_Pin,GPIO_PIN_RESET)
#define DDS2_RESET_1()		HAL_GPIO_WritePin(DDS_RST_Y_GPIO_Port,DDS_RST_Y_Pin,GPIO_PIN_SET)
#define DDS2_FQUP_0()			HAL_GPIO_WritePin(DDS_FQUP_Y_GPIO_Port,DDS_FQUP_Y_Pin,GPIO_PIN_RESET)
#define DDS2_FQUP_1()			HAL_GPIO_WritePin(DDS_FQUP_Y_GPIO_Port,DDS_FQUP_Y_Pin,GPIO_PIN_SET)
#define DDS2_WCLK_0()			HAL_GPIO_WritePin(DDS_WCLK_Y_GPIO_Port,DDS_WCLK_Y_Pin,GPIO_PIN_RESET)
#define DDS2_WCLK_1()			HAL_GPIO_WritePin(DDS_WCLK_Y_GPIO_Port,DDS_WCLK_Y_Pin,GPIO_PIN_SET)
#define DDS2_DATA_0()			HAL_GPIO_WritePin(DDS_DATA_Y_GPIO_Port,DDS_DATA_Y_Pin,GPIO_PIN_RESET)
#define DDS2_DATA_1()			HAL_GPIO_WritePin(DDS_DATA_Y_GPIO_Port,DDS_DATA_Y_Pin,GPIO_PIN_SET)

#define DDS3_RESET_0()		HAL_GPIO_WritePin(DDS_RST_Z_GPIO_Port,DDS_RST_Z_Pin,GPIO_PIN_RESET)
#define DDS3_RESET_1()		HAL_GPIO_WritePin(DDS_RST_Z_GPIO_Port,DDS_RST_Z_Pin,GPIO_PIN_SET)
#define DDS3_FQUP_0()			HAL_GPIO_WritePin(DDS_FQUP_Z_GPIO_Port,DDS_FQUP_Z_Pin,GPIO_PIN_RESET)
#define DDS3_FQUP_1()			HAL_GPIO_WritePin(DDS_FQUP_Z_GPIO_Port,DDS_FQUP_Z_Pin,GPIO_PIN_SET)
#define DDS3_WCLK_0()			HAL_GPIO_WritePin(DDS_WCLK_Z_GPIO_Port,DDS_WCLK_Z_Pin,GPIO_PIN_RESET)
#define DDS3_WCLK_1()			HAL_GPIO_WritePin(DDS_WCLK_Z_GPIO_Port,DDS_WCLK_Z_Pin,GPIO_PIN_SET)
#define DDS3_DATA_0()			HAL_GPIO_WritePin(DDS_DATA_Z_GPIO_Port,DDS_DATA_Z_Pin,GPIO_PIN_RESET)
#define DDS3_DATA_1()			HAL_GPIO_WritePin(DDS_DATA_Z_GPIO_Port,DDS_DATA_Z_Pin,GPIO_PIN_SET)

void dds_int(uint8_t dds) 
{
	if (dds == 1) // Kenh X
	{
		// Toggle DDS_RESET
		DDS1_RESET_0();	HAL_Delay(5);
		DDS1_RESET_1();	HAL_Delay(5);
		DDS1_RESET_0();
		// Toggle DDS_CLK
		DDS1_WCLK_1();
		DDS1_WCLK_0();
		// Toggle DDS_DATA
		DDS1_DATA_1();
		DDS1_DATA_0();
	}
	if (dds == 2)  // Kenh Y
	{
		// Toggle DDS_RESET
		DDS2_RESET_0();	HAL_Delay(5);
		DDS2_RESET_1();	HAL_Delay(5);
		DDS2_RESET_0();
		// Toggle DDS_CLK
		DDS2_WCLK_1();
		DDS2_WCLK_0();
		// Toggle DDS_DATA
		DDS2_DATA_1();
		DDS2_DATA_0();
	}
	if (dds == 3)  // Kenh Z
	{
		// Toggle DDS_RESET
		DDS3_RESET_0();	HAL_Delay(5);
		DDS3_RESET_1();	HAL_Delay(5);
		DDS3_RESET_0();
		// Toggle DDS_CLK
		DDS3_WCLK_1();
		DDS3_WCLK_0();
		// Toggle DDS_DATA
		DDS3_DATA_1();
		DDS3_DATA_0();
	}
}
void send_8bit(uint8_t dds)
{
	uint8_t i;
	if (dds == 1)  // Kenh X
	{
		for (i=0;i<8;i++)
		{
			DDS1_DATA_0();
			// Toggle DDS_CLK
			DDS1_WCLK_1();
			DDS1_WCLK_0();
		}
	}
	if (dds == 2)   // Kenh Y
	{
		for (i=0;i<8;i++)
		{
			DDS2_DATA_0();
			// Toggle DDS_CLK
			DDS2_WCLK_1();
			DDS2_WCLK_0();
		}
	}
	if (dds == 3)   // Kenh Z
	{
		for (i=0;i<8;i++)
		{
			DDS3_DATA_0();
			// Toggle DDS_CLK
			DDS3_WCLK_1();
			DDS3_WCLK_0();
		}
	}
}

void send_word(uint8_t dds,uint32_t word)
{
	uint8_t	i;
	for (i = 0; i<32; i++) 
	{
		if (dds == 1)  // Kenh X
		{
			if (word & 1)
				DDS1_DATA_1();
			else
				DDS1_DATA_0();
				DDS1_WCLK_1();
				DDS1_WCLK_0();
			word >>= 1;
		}
		if (dds == 2)  // Kenh Y
		{
			if (word & 1)
				DDS2_DATA_1();
			else
				DDS2_DATA_0();
				DDS2_WCLK_1();
				DDS2_WCLK_0();
			word >>= 1;
		}
		if (dds == 3)  // Kenh Z
		{
			if (word & 1)
				DDS3_DATA_1();
			else
				DDS3_DATA_0();
				DDS3_WCLK_1();
				DDS3_WCLK_0();
			word >>= 1;
		}
	}
}
void set_freq(uint8_t dds,uint32_t freq)
{
	double freq_temp;
	uint32_t	config_word;
	
	freq_temp = (double) 4294967295 / AD9850_CLOCK;
	freq_temp *= freq;
	config_word = freq_temp;
	if (dds == 1)  // Kenh X
	{
		send_word(1,config_word);
		send_8bit(1);
		// Toggle FQUP
		DDS1_FQUP_0(); HAL_Delay(5);
		DDS1_FQUP_1(); HAL_Delay(5);
		DDS1_FQUP_0();
		
	}
	if (dds == 2)  // Kenh Y
	{
		send_word(2,config_word);
		send_8bit(2);
		// Toggle FQUP
		DDS2_FQUP_0(); HAL_Delay(5);
		DDS2_FQUP_1(); HAL_Delay(5);
		DDS2_FQUP_0();
		
	}
	if (dds == 3)  // Kenh Z
	{
		send_word(3,config_word);
		send_8bit(3);
		// Toggle FQUP
		DDS3_FQUP_0(); HAL_Delay(5);
		DDS3_FQUP_1(); HAL_Delay(5);
		DDS3_FQUP_0();
		
	}
}




