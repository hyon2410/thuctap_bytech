/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * @file           : main.c
  * @brief          : Main program body
  ******************************************************************************
  * @attention
  *
  * Copyright (c) 2023 STMicroelectronics.
  * All rights reserved.
  *
  * This software is licensed under terms that can be found in the LICENSE file
  * in the root directory of this software component.
  * If no LICENSE file comes with this software, it is provided AS-IS.
  *
  ******************************************************************************
  */
/* USER CODE END Header */
/* Includes ------------------------------------------------------------------*/
#include "main.h"

/* Private includes ----------------------------------------------------------*/
/* USER CODE BEGIN Includes */

#include "stm32f4xx_hal.h"
#include <string.h>
#include <stdio.h>
#include <stdarg.h>
#include <math.h>

#include "DDS_hal.h"
#include "TFT_LCD_hal.h"
#include "Eeprom_hal.h"
#include "Compass_hal.h"
#include "Debug_hal.h"

/* USER CODE END Includes */

/* Private typedef -----------------------------------------------------------*/
/* USER CODE BEGIN PTD */

/* USER CODE END PTD */

/* Private define ------------------------------------------------------------*/
/* USER CODE BEGIN PD */
/* USER CODE END PD */

/* Private macro -------------------------------------------------------------*/
/* USER CODE BEGIN PM */

/* USER CODE END PM */

/* Private variables ---------------------------------------------------------*/
ADC_HandleTypeDef hadc1;
ADC_HandleTypeDef hadc2;
ADC_HandleTypeDef hadc3;

TIM_HandleTypeDef htim2;
TIM_HandleTypeDef htim3;

UART_HandleTypeDef huart4;
UART_HandleTypeDef huart3;

/* USER CODE BEGIN PV */

// define LCD variable
#define UsartBufLen 100
uint8_t Usart3Buf[UsartBufLen];
uint8_t		page = 0;
extern uint8_t 	LCD_RX_buff[LCD_RX_BYTE];
extern uint16_t 	LCD_RX_index;
extern uint16_t  LCD_RX_timeout;

// define Timer variables
uint16_t	tick_1ms = 1, tick_10ms = 10, tick_100ms = 100, tick_1000ms = 2000;
uint8_t		flag_1ms = 1, flag_10ms = 0, flag_100ms = 0, flag_1000ms = 0;

// define UART buffer variables
uint8_t debug_get_buff=0,lcd_get_buff=0,imu_get_buff=0,gps_get_buff=0,lora_get_buff=0;

// define ADC variables
uint32_t	adc_buff_1[100],adc_buff_2[100],adc_buff_3[100];
uint32_t	adc_value_1=0,adc_value_2=0,adc_value_3=0;
uint32_t	analog = 0,analog_1z=0,analog_2y=0,analog_3x=0;
uint16_t			V = 0,V_z=0,V_y=0,V_x=0;

// define eeprom value
//uint32_t 	default_freq_ss1	= 70000;  //A020
//uint32_t 	default_freq_ss2	= 70000;  //A010
//uint32_t 	default_freq_ss3	= 70000;  //A004 

uint32_t 	default_freq_ss1	= 32900;  
uint32_t 	default_freq_ss2	= 33780;  
uint32_t 	default_freq_ss3	= 33040; 

// define eeprom value
uint32_t 	best_freq_ss1 = 0;
uint32_t	best_freq_ss2 = 0;
uint32_t	best_freq_ss3 = 0;

uint32_t	best_value_ss1 = 0;
uint32_t	best_value_ss2 = 0;
uint32_t	best_value_ss3 = 0;

uint32_t ss1_temp, ss2_temp, ss3_temp;

// define flags variables
#define BREATH_BYTE	100
extern uint8_t 	LCD_RX_flag;

uint8_t start_flag = 0, stop_flag = 0, reset_flag = 0;
uint16_t index_breathing = 0;
uint16_t breathing_rate = 0, breathing_rate_total = 0;
uint32_t time_mesua = 0, time_1min = 0;
uint16_t val_breathing[BREATH_BYTE] = {0}, val_current[BREATH_BYTE] = {0}, val_max = 0, val_min = 0;
uint16_t val_threshold = 40;		// Gia tri nguong

uint8_t edge = 0;
uint16_t count = 0, count_flag = 0;


uint16_t state = 0;
uint16_t current_value[BREATH_BYTE] = {0}, mesua_value[BREATH_BYTE] = {0}, total_value = 0;	

uint32_t time_op = 0, hour_op = 0, minute_op = 0, second_op = 0;
uint8_t time_flag = 0, hour_flag = 0, minute_flag = 0, second_flag = 0;
uint32_t timer3_flag = 0;

/* USER CODE END PV */

/* Private function prototypes -----------------------------------------------*/
void SystemClock_Config(void);
static void MX_GPIO_Init(void);
static void MX_ADC1_Init(void);
static void MX_ADC2_Init(void);
static void MX_ADC3_Init(void);
static void MX_UART4_Init(void);
static void MX_USART3_UART_Init(void);
static void MX_TIM2_Init(void);
static void MX_TIM3_Init(void);

/* Private user code ---------------------------------------------------------*/
/* USER CODE BEGIN 0 */

void HAL_ADC_ConvCpltCallback(ADC_HandleTypeDef* hadc)
{
	static uint16_t adc_count_3=0;		
	// ADC3 - Sensor X Axis
	if (adc_count_3<100)
	{
		if(hadc->Instance == hadc3.Instance)
		{
			adc_buff_3[adc_count_3] = HAL_ADC_GetValue(&hadc3);
			adc_value_3 += adc_buff_3[adc_count_3];
			adc_count_3++;
		}		
	}
	else
	{
		analog_3x = adc_value_3/100;
		V_x = (float)analog_3x*3300/4096;
		adc_count_3 = 0;
		adc_value_3 = 0;
	}
}

////////////////////////////////////////////////////////////////////
void LCD_Page(void)
{
	uint8_t clkItem=0;
	for(clkItem=0;clkItem<LCD_RX_index;clkItem++)
	{
		//xu ly nut START/STOP - Page 1
		if((LCD_RX_buff[clkItem] == 'S')&&(LCD_RX_buff[clkItem+1] == 'T')&&(LCD_RX_buff[clkItem+2] == 'A')&&(LCD_RX_buff[clkItem+3] == 'R')&&
			(LCD_RX_buff[clkItem+4] == 'T')&&(LCD_RX_buff[clkItem+5] == 'O')&&(LCD_RX_buff[clkItem+6] == 'N')){start_flag = 1;}
		if((LCD_RX_buff[clkItem] == 'S')&&(LCD_RX_buff[clkItem+1] == 'T')&&(LCD_RX_buff[clkItem+2] == 'A')&&(LCD_RX_buff[clkItem+3] == 'R')&&
			(LCD_RX_buff[clkItem+4] == 'T')&&(LCD_RX_buff[clkItem+5] == 'O')&&(LCD_RX_buff[clkItem+6] == 'F')&&(LCD_RX_buff[clkItem+7] == 'F')){start_flag = 0;}	
		
		//xu ly nut RESET - Page 1
		if((LCD_RX_buff[clkItem] == 'R')&&(LCD_RX_buff[clkItem+1] == 'E')&&(LCD_RX_buff[clkItem+2] == 'S')&&(LCD_RX_buff[clkItem+3] == 'E')&&
			(LCD_RX_buff[clkItem+4] == 'T')&&(LCD_RX_buff[clkItem+5] == 'O')&&(LCD_RX_buff[clkItem+6] == 'N')){reset_flag = 1;}
		if((LCD_RX_buff[clkItem] == 'R')&&(LCD_RX_buff[clkItem+1] == 'E')&&(LCD_RX_buff[clkItem+2] == 'S')&&(LCD_RX_buff[clkItem+3] == 'E')&&
			(LCD_RX_buff[clkItem+4] == 'T')&&(LCD_RX_buff[clkItem+5] == 'O')&&(LCD_RX_buff[clkItem+6] == 'F')&&(LCD_RX_buff[clkItem+7] == 'F')){reset_flag = 0;}	

	}
}


uint16_t value_previous = 0, value_current = 0, value_next = 0;
uint16_t min_value_buff[BREATH_BYTE] = {0};
uint16_t value_max = 0, value_min = 3300;
//uint16_t value_max = 172, value_min = 154;
uint8_t calib_max = 0, calib_min = 0;
/////////////////////////////////////////////////////////
void Calib_max(void)
{
	uint16_t t, k, i, j = 0;
	uint16_t buff_scan[100] = {0};
	uint32_t value = 0, total_value = 0, value_temp = 0, value_best = 0;
	
	calib_max = 0;
//	value = V_x;
	__HAL_UART_DISABLE_IT(&huart3,UART_IT_RXNE);
	for (t = 0;t<500;t++)
	{
		set_freq(1,load_freq_ss1());
		HAL_Delay(10);
		value = V_x;
		if(value > value_max)
		{
			for(i = 0; i<=100; i++)
			{
				value = V_x;
				if(value > value_max)
				{
					for(j = 0; j<=100; j++)
					{
						value = V_x;
						if(value > value_max)
						{
							value_max = value;
						}
					}
				}
			}
		}
	}
	__HAL_UART_ENABLE_IT(&huart3,UART_IT_RXNE);
	calib_max = 1;
}

/////////////////////////////////////////////////////////
void Calib_min(void)
{
		uint16_t t, k, i, j = 0;
	uint16_t buff_scan[100] = {0};
	uint32_t value = 0, total_value = 0;
	
	calib_min = 0;
//	value = V_x;
	__HAL_UART_DISABLE_IT(&huart3,UART_IT_RXNE);
	for (t = 0;t<500;t++)
	{
		set_freq(1,load_freq_ss1());
		HAL_Delay(10);
		value = V_x;
		if(value < value_min)
		{
			for(i = 0; i<=100; i++)
			{
				value = V_x;
				if(value < value_min)
				{
					for(j = 0; j<=100; j++)
					{
						value = V_x;
						if(value < value_min)
						{
							value_min = value;
						}
					}
				}
			}
		}
	}

	__HAL_UART_ENABLE_IT(&huart3,UART_IT_RXNE);
	calib_min = 1;
}

////////////////////////////////////////////////////////////////////

void Count_breathing(void)
{
uint8_t temp = 0;
uint32_t f_rate = 0;
uint16_t i, j, k = 0;

//	value_current = V_x;
//	if (minute_flag == 0)
//	{
		for (i = 0;i<2;i++)
		{
//			mesua_value[i] = V_x;
			value_current = V_x;
		  if (value_current <= value_min)
			{
				for(j=0; j<2; j++)
				{
					value_next = V_x;
					if (value_next <= value_min)
					{
						count_flag = 1;						
					}
				}
				
			}
			else count_flag = 0;
		}
			
			
//			value_previous = mesua_value[i-2];
//			value_current = mesua_value[i-1];
//			value_next = mesua_value[i];
//						
//			if (value_previous < value_max)
//			{		
//				val_min = value_previous;					
//				if (value_current <= value_previous)
//				{
//					for (j=0; j<10; j++)
//					{}
////					value_current = V_x;
//					if (value_current < value_previous)
//					{						
//						val_min = value_current;				
//						if (value_current > value_next)	// neu tiep tuc giam
//						{	
//							for (j=0; j<10; j++)
//							{}
//							if (value_current > value_next)	// neu tiep tuc giam
//							{									
////								val_min = value_next;
//							}									
//							if (value_current < value_next)	// Neu bat dau tang
//							{							
//								val_min = value_current;
//								count_flag = 1;
//		//						count = count + (float)0.5;
//							}
//						}
//					}
//				}
//			}
//			else {count_flag = 0;}
//		}
//	}
			
			
//		if(value_current <= value_max)
//		{
//			for(i = 0; i<=1000; i++)
//			{
//				if(value_current >= value_max)
//				{
//					for(j = 0; j<=5000; j++)
//					{
//						if(value_current >= value_max)
//						{}
//					}					
//				}			
//			}
////			if(value_current > value_max)
////			{
//				count_flag = 1;
////			}				
//		}
//		else {count_flag = 0;}	
//	}

	if(count_flag == 1)
	{
//		HAL_Delay(5);
		count++;
//		count_flag = 0;
	}
		
	if (minute_flag == 1)
	{
		breathing_rate = count;
		count = 0;
		minute_flag = 0;
		count_flag = 0;
	}
}		

////////////////////////////////////////////////////////////////////
void LCD_Process(void)
{	
//	LCD_Printf("add 12,0,%d%c%c%c",(uint16_t)V_x,255,255,255);
	
//	if(start_flag  == 1)
//	{
		HAL_TIM_Base_Start_IT(&htim2);
//		HAL_TIM_Base_Start_IT(&htim3);	
		Count_breathing();	
		LCD_Printf("t12.txt=\"%d:%d:%d\"%c%c%c",hour_op,minute_op,second_op,255,255,255);		// Thoi gian hoat dong
		LCD_Printf("t0.txt=\"%d\"%c%c%c",breathing_rate,255,255,255);	// So nhip tho
	
		
//		if (flag_10ms == 1)
//		{
//			//HAL_Delay(50);	

////			LCD_Printf("t12.txt=\"%d\"%c%c%c",breathing_rate,255,255,255);	// So nhip tho
////			LCD_Printf("add 12,0,%d%c%c%c",(uint16_t)analog_3x,255,255,255);		// Duong mau xanh lam
////			LCD_Printf("add 12,0,%d%c%c%c",(uint16_t)value_next,255,255,255);		// Duong mau xanh lam
			LCD_Printf("add 12,0,%d%c%c%c",(uint16_t)V_x,255,255,255);		// Duong mau xanh lam
////			HAL_GPIO_TogglePin(DB_LED_GPIO_Port,DB_LED_Pin);
//			flag_10ms = 0;
//		}
//	}
//	
//	if(start_flag  == 0)
//	{		
//		HAL_TIM_Base_Stop_IT(&htim2);
//	}
//	
//	if(reset_flag  == 1)
//	{		
////		Calib();
//		start_flag = 0;		
//		HAL_TIM_Base_Stop_IT(&htim2);
//		count = 0;
//		index_breathing = 0;
//		breathing_rate = 0;
//		second_op = 0;
//		minute_op = 0;
//		hour_op = 0;
//		LCD_Printf("t0.txt=\"0\"%c%c%c",255,255,255);	// So nhip tho
//		LCD_Printf("t12.txt=\"0:0:0\"%c%c%c",255,255,255);		// Thoi gian hoat dong
//	}		
}

/////////////////////////////////////////////////////////////////////
void HAL_TIM_PeriodElapsedCallback(TIM_HandleTypeDef *htim)
{
  /* Prevent unused argument(s) compilation warning */
  UNUSED(htim);

	if(htim->Instance == htim2.Instance)
	{
		second_op++;
		
		if (second_op == 60) 
		{
			minute_flag = 1;
			minute_op++;
			second_op = 0;
		}
		
		if (minute_op == 60) 
		{
			hour_op++;
			minute_op = 0;
		}		
	}
}

////////////////////////////////////////////////////////////////////
void HAL_UART_RxCpltCallback(UART_HandleTypeDef *huart)
{
	if(huart->Instance==huart3.Instance)
	{
		HAL_UART_Receive_IT(&huart3,Usart3Buf,1);
		LCD_Getc(Usart3Buf[0]);
	}	
}

/* USER CODE END 0 */

int main(void)
{
  HAL_Init();
  SystemClock_Config();
  MX_GPIO_Init();
  MX_ADC1_Init();
  MX_ADC2_Init();
  MX_ADC3_Init();
  MX_UART4_Init();
  MX_USART3_UART_Init();
  MX_TIM2_Init();
  MX_TIM3_Init();
  /* USER CODE BEGIN 2 */
	
	HAL_FLASH_Unlock();
	EE_Init();
	
	dds_int(1);	
	save_freq_ss1(default_freq_ss1);
	ss1_temp = load_freq_ss1();
	
	Calib_max();
	Calib_min();
	
  /* USER CODE END 2 */

  /* Infinite loop */
  /* USER CODE BEGIN WHILE */
  while (1)
  {
    /* USER CODE END WHILE */

    /* USER CODE BEGIN 3 */

		set_freq(1,load_freq_ss1());

		LCD_Page();
		LCD_Process();		

  }
  /* USER CODE END 3 */
}

/**
  * @brief System Clock Configuration
  * @retval None
  */
void SystemClock_Config(void)
{
  RCC_OscInitTypeDef RCC_OscInitStruct = {0};
  RCC_ClkInitTypeDef RCC_ClkInitStruct = {0};

  /** Configure the main internal regulator output voltage
  */
  __HAL_RCC_PWR_CLK_ENABLE();
  __HAL_PWR_VOLTAGESCALING_CONFIG(PWR_REGULATOR_VOLTAGE_SCALE3);

  /** Initializes the RCC Oscillators according to the specified parameters
  * in the RCC_OscInitTypeDef structure.
  */
  RCC_OscInitStruct.OscillatorType = RCC_OSCILLATORTYPE_HSE;
  RCC_OscInitStruct.HSEState = RCC_HSE_ON;
  RCC_OscInitStruct.PLL.PLLState = RCC_PLL_ON;
  RCC_OscInitStruct.PLL.PLLSource = RCC_PLLSOURCE_HSE;
  RCC_OscInitStruct.PLL.PLLM = 8;
  RCC_OscInitStruct.PLL.PLLN = 200;
  RCC_OscInitStruct.PLL.PLLP = RCC_PLLP_DIV2;
  RCC_OscInitStruct.PLL.PLLQ = 4;
  if (HAL_RCC_OscConfig(&RCC_OscInitStruct) != HAL_OK)
  {
    Error_Handler();
  }

  /** Initializes the CPU, AHB and APB buses clocks
  */
  RCC_ClkInitStruct.ClockType = RCC_CLOCKTYPE_HCLK|RCC_CLOCKTYPE_SYSCLK
                              |RCC_CLOCKTYPE_PCLK1|RCC_CLOCKTYPE_PCLK2;
  RCC_ClkInitStruct.SYSCLKSource = RCC_SYSCLKSOURCE_PLLCLK;
  RCC_ClkInitStruct.AHBCLKDivider = RCC_SYSCLK_DIV1;
  RCC_ClkInitStruct.APB1CLKDivider = RCC_HCLK_DIV4;
  RCC_ClkInitStruct.APB2CLKDivider = RCC_HCLK_DIV4;

  if (HAL_RCC_ClockConfig(&RCC_ClkInitStruct, FLASH_LATENCY_3) != HAL_OK)
  {
    Error_Handler();
  }
}

/**
  * @brief ADC1 Initialization Function
  * @param None
  * @retval None
  */
static void MX_ADC1_Init(void)
{

  /* USER CODE BEGIN ADC1_Init 0 */
	
	__HAL_RCC_ADC1_CLK_ENABLE();
	__HAL_RCC_GPIOC_CLK_ENABLE();
	
  /* USER CODE END ADC1_Init 0 */

  ADC_ChannelConfTypeDef sConfig = {0};

  /* USER CODE BEGIN ADC1_Init 1 */

  /* USER CODE END ADC1_Init 1 */

  /** Configure the global features of the ADC (Clock, Resolution, Data Alignment and number of conversion)
  */
  hadc1.Instance = ADC1;
  hadc1.Init.ClockPrescaler = ADC_CLOCK_SYNC_PCLK_DIV6;
  hadc1.Init.Resolution = ADC_RESOLUTION_12B;
  hadc1.Init.ScanConvMode = DISABLE;
  hadc1.Init.ContinuousConvMode = ENABLE;
  hadc1.Init.DiscontinuousConvMode = DISABLE;
  hadc1.Init.ExternalTrigConvEdge = ADC_EXTERNALTRIGCONVEDGE_NONE;
  hadc1.Init.ExternalTrigConv = ADC_SOFTWARE_START;
  hadc1.Init.DataAlign = ADC_DATAALIGN_RIGHT;
  hadc1.Init.NbrOfConversion = 1;
  hadc1.Init.DMAContinuousRequests = DISABLE;
  hadc1.Init.EOCSelection = ADC_EOC_SINGLE_CONV;
  if (HAL_ADC_Init(&hadc1) != HAL_OK)
  {
    Error_Handler();
  }

  /** Configure for the selected ADC regular channel its corresponding rank in the sequencer and its sample time.
  */
  sConfig.Channel = ADC_CHANNEL_10;
  sConfig.Rank = 1;
  sConfig.SamplingTime = ADC_SAMPLETIME_480CYCLES;
  if (HAL_ADC_ConfigChannel(&hadc1, &sConfig) != HAL_OK)
  {
    Error_Handler();
  }
  /* USER CODE BEGIN ADC1_Init 2 */
	
	HAL_ADC_Start_IT(&hadc1);
	
  /* USER CODE END ADC1_Init 2 */

}

/**
  * @brief ADC2 Initialization Function
  * @param None
  * @retval None
  */
static void MX_ADC2_Init(void)
{

  /* USER CODE BEGIN ADC2_Init 0 */
	
	__HAL_RCC_ADC2_CLK_ENABLE();
	__HAL_RCC_GPIOC_CLK_ENABLE();
	
  /* USER CODE END ADC2_Init 0 */

  ADC_ChannelConfTypeDef sConfig = {0};

  /* USER CODE BEGIN ADC2_Init 1 */

  /* USER CODE END ADC2_Init 1 */

  /** Configure the global features of the ADC (Clock, Resolution, Data Alignment and number of conversion)
  */
  hadc2.Instance = ADC2;
  hadc2.Init.ClockPrescaler = ADC_CLOCK_SYNC_PCLK_DIV6;
  hadc2.Init.Resolution = ADC_RESOLUTION_12B;
  hadc2.Init.ScanConvMode = DISABLE;
  hadc2.Init.ContinuousConvMode = ENABLE;
  hadc2.Init.DiscontinuousConvMode = DISABLE;
  hadc2.Init.ExternalTrigConvEdge = ADC_EXTERNALTRIGCONVEDGE_NONE;
  hadc2.Init.ExternalTrigConv = ADC_SOFTWARE_START;
  hadc2.Init.DataAlign = ADC_DATAALIGN_RIGHT;
  hadc2.Init.NbrOfConversion = 1;
  hadc2.Init.DMAContinuousRequests = DISABLE;
  hadc2.Init.EOCSelection = ADC_EOC_SINGLE_CONV;
  if (HAL_ADC_Init(&hadc2) != HAL_OK)
  {
    Error_Handler();
  }

  /** Configure for the selected ADC regular channel its corresponding rank in the sequencer and its sample time.
  */
  sConfig.Channel = ADC_CHANNEL_11;
  sConfig.Rank = 1;
  sConfig.SamplingTime = ADC_SAMPLETIME_480CYCLES;
  if (HAL_ADC_ConfigChannel(&hadc2, &sConfig) != HAL_OK)
  {
    Error_Handler();
  }
  /* USER CODE BEGIN ADC2_Init 2 */
	
	HAL_ADC_Start_IT(&hadc2);
	
  /* USER CODE END ADC2_Init 2 */

}

/**
  * @brief ADC3 Initialization Function
  * @param None
  * @retval None
  */
static void MX_ADC3_Init(void)
{

  /* USER CODE BEGIN ADC3_Init 0 */
	
	__HAL_RCC_ADC3_CLK_ENABLE();
	__HAL_RCC_GPIOC_CLK_ENABLE();
	
  /* USER CODE END ADC3_Init 0 */

  ADC_ChannelConfTypeDef sConfig = {0};

  /* USER CODE BEGIN ADC3_Init 1 */

  /* USER CODE END ADC3_Init 1 */

  /** Configure the global features of the ADC (Clock, Resolution, Data Alignment and number of conversion)
  */
  hadc3.Instance = ADC3;
  hadc3.Init.ClockPrescaler = ADC_CLOCK_SYNC_PCLK_DIV6;
  hadc3.Init.Resolution = ADC_RESOLUTION_12B;
  hadc3.Init.ScanConvMode = DISABLE;
  hadc3.Init.ContinuousConvMode = ENABLE;
  hadc3.Init.DiscontinuousConvMode = DISABLE;
  hadc3.Init.ExternalTrigConvEdge = ADC_EXTERNALTRIGCONVEDGE_NONE;
  hadc3.Init.ExternalTrigConv = ADC_SOFTWARE_START;
  hadc3.Init.DataAlign = ADC_DATAALIGN_RIGHT;
  hadc3.Init.NbrOfConversion = 1;
  hadc3.Init.DMAContinuousRequests = DISABLE;
  hadc3.Init.EOCSelection = ADC_EOC_SINGLE_CONV;
  if (HAL_ADC_Init(&hadc3) != HAL_OK)
  {
    Error_Handler();
  }

  /** Configure for the selected ADC regular channel its corresponding rank in the sequencer and its sample time.
  */
  sConfig.Channel = ADC_CHANNEL_12;
  sConfig.Rank = 1;
  sConfig.SamplingTime = ADC_SAMPLETIME_480CYCLES;
  if (HAL_ADC_ConfigChannel(&hadc3, &sConfig) != HAL_OK)
  {
    Error_Handler();
  }
  /* USER CODE BEGIN ADC3_Init 2 */
	
	HAL_ADC_Start_IT(&hadc3);
	
  /* USER CODE END ADC3_Init 2 */

}

/**
  * @brief TIM2 Initialization Function
  * @param None
  * @retval None
  */
static void MX_TIM2_Init(void)
{

  /* USER CODE BEGIN TIM2_Init 0 */

  /* USER CODE END TIM2_Init 0 */

  TIM_ClockConfigTypeDef sClockSourceConfig = {0};
  TIM_MasterConfigTypeDef sMasterConfig = {0};

  /* USER CODE BEGIN TIM2_Init 1 */

  /* USER CODE END TIM2_Init 1 */
  htim2.Instance = TIM2;
  htim2.Init.Prescaler = 100-1;
  htim2.Init.CounterMode = TIM_COUNTERMODE_UP;
  htim2.Init.Period = (1000000-1)/2;
  htim2.Init.ClockDivision = TIM_CLOCKDIVISION_DIV1;
  htim2.Init.AutoReloadPreload = TIM_AUTORELOAD_PRELOAD_ENABLE;
  if (HAL_TIM_Base_Init(&htim2) != HAL_OK)
  {
    Error_Handler();
  }
  sClockSourceConfig.ClockSource = TIM_CLOCKSOURCE_INTERNAL;
  if (HAL_TIM_ConfigClockSource(&htim2, &sClockSourceConfig) != HAL_OK)
  {
    Error_Handler();
  }
  sMasterConfig.MasterOutputTrigger = TIM_TRGO_RESET;
  sMasterConfig.MasterSlaveMode = TIM_MASTERSLAVEMODE_DISABLE;
  if (HAL_TIMEx_MasterConfigSynchronization(&htim2, &sMasterConfig) != HAL_OK)
  {
    Error_Handler();
  }
  /* USER CODE BEGIN TIM2_Init 2 */

  /* USER CODE END TIM2_Init 2 */

}

/**
  * @brief TIM3 Initialization Function
  * @param None
  * @retval None
  */
static void MX_TIM3_Init(void)
{

  /* USER CODE BEGIN TIM3_Init 0 */

  /* USER CODE END TIM3_Init 0 */

  TIM_ClockConfigTypeDef sClockSourceConfig = {0};
  TIM_MasterConfigTypeDef sMasterConfig = {0};

  /* USER CODE BEGIN TIM3_Init 1 */

  /* USER CODE END TIM3_Init 1 */
  htim3.Instance = TIM3;
  htim3.Init.Prescaler = 100-1;
  htim3.Init.CounterMode = TIM_COUNTERMODE_UP;
  htim3.Init.Period = 1000-1;
  htim3.Init.ClockDivision = TIM_CLOCKDIVISION_DIV1;
  htim3.Init.AutoReloadPreload = TIM_AUTORELOAD_PRELOAD_ENABLE;
  if (HAL_TIM_Base_Init(&htim3) != HAL_OK)
  {
    Error_Handler();
  }
  sClockSourceConfig.ClockSource = TIM_CLOCKSOURCE_INTERNAL;
  if (HAL_TIM_ConfigClockSource(&htim3, &sClockSourceConfig) != HAL_OK)
  {
    Error_Handler();
  }
  sMasterConfig.MasterOutputTrigger = TIM_TRGO_RESET;
  sMasterConfig.MasterSlaveMode = TIM_MASTERSLAVEMODE_DISABLE;
  if (HAL_TIMEx_MasterConfigSynchronization(&htim3, &sMasterConfig) != HAL_OK)
  {
    Error_Handler();
  }
  /* USER CODE BEGIN TIM3_Init 2 */

  /* USER CODE END TIM3_Init 2 */

}

/**
  * @brief UART4 Initialization Function
  * @param None
  * @retval None
  */
static void MX_UART4_Init(void)
{

  /* USER CODE BEGIN UART4_Init 0 */

  /* USER CODE END UART4_Init 0 */

  /* USER CODE BEGIN UART4_Init 1 */

  /* USER CODE END UART4_Init 1 */
  huart4.Instance = UART4;
  huart4.Init.BaudRate = 115200;
  huart4.Init.WordLength = UART_WORDLENGTH_8B;
  huart4.Init.StopBits = UART_STOPBITS_1;
  huart4.Init.Parity = UART_PARITY_NONE;
  huart4.Init.Mode = UART_MODE_TX_RX;
  huart4.Init.HwFlowCtl = UART_HWCONTROL_NONE;
  huart4.Init.OverSampling = UART_OVERSAMPLING_16;
  if (HAL_UART_Init(&huart4) != HAL_OK)
  {
    Error_Handler();
  }
  /* USER CODE BEGIN UART4_Init 2 */

	__HAL_UART_ENABLE_IT(&huart4, UART_IT_RXNE);
	HAL_UART_Receive_IT(&huart4, &debug_get_buff,1);
	
  /* USER CODE END UART4_Init 2 */

}

/**
  * @brief USART3 Initialization Function
  * @param None
  * @retval None
  */
static void MX_USART3_UART_Init(void)
{

  /* USER CODE BEGIN USART3_Init 0 */

  /* USER CODE END USART3_Init 0 */

  /* USER CODE BEGIN USART3_Init 1 */

  /* USER CODE END USART3_Init 1 */
  huart3.Instance = USART3;
  huart3.Init.BaudRate = 9600;
  huart3.Init.WordLength = UART_WORDLENGTH_8B;
  huart3.Init.StopBits = UART_STOPBITS_1;
  huart3.Init.Parity = UART_PARITY_NONE;
  huart3.Init.Mode = UART_MODE_TX_RX;
  huart3.Init.HwFlowCtl = UART_HWCONTROL_NONE;
  huart3.Init.OverSampling = UART_OVERSAMPLING_16;
  if (HAL_UART_Init(&huart3) != HAL_OK)
  {
    Error_Handler();
  }
  /* USER CODE BEGIN USART3_Init 2 */
	
	__HAL_UART_ENABLE_IT(&huart3, UART_IT_RXNE);
	HAL_UART_Receive_IT(&huart3, Usart3Buf,1);
	
  /* USER CODE END USART3_Init 2 */

}

/**
  * @brief GPIO Initialization Function
  * @param None
  * @retval None
  */
static void MX_GPIO_Init(void)
{
  GPIO_InitTypeDef GPIO_InitStruct = {0};

  /* GPIO Ports Clock Enable */
  __HAL_RCC_GPIOE_CLK_ENABLE();
  __HAL_RCC_GPIOF_CLK_ENABLE();
  __HAL_RCC_GPIOH_CLK_ENABLE();
  __HAL_RCC_GPIOC_CLK_ENABLE();
  __HAL_RCC_GPIOB_CLK_ENABLE();
  __HAL_RCC_GPIOG_CLK_ENABLE();
  __HAL_RCC_GPIOD_CLK_ENABLE();
  __HAL_RCC_GPIOA_CLK_ENABLE();

  /*Configure GPIO pin Output Level */
  HAL_GPIO_WritePin(GPIOE, DB_LED_Pin|BUZZ_Pin, GPIO_PIN_RESET);

  /*Configure GPIO pin Output Level */
  HAL_GPIO_WritePin(GPIOF, DDS_RST_Z_Pin|DDS_FQUP_Z_Pin|DDS_WCLK_Z_Pin|DDS_DATA_Z_Pin
                          |LORA_M1_Pin|LORA_M0_Pin|DDS_DATA_Y_Pin|DDS_WCLK_Y_Pin
                          |DDS_FQUP_Y_Pin|DDS_RST_Y_Pin, GPIO_PIN_RESET);

  /*Configure GPIO pin Output Level */
  HAL_GPIO_WritePin(DC_COIL_Z_GPIO_Port, DC_COIL_Z_Pin, GPIO_PIN_SET);

  /*Configure GPIO pin Output Level */
  HAL_GPIO_WritePin(GPIOB, DC_COIL_Y_Pin|DC_COIL_X_Pin, GPIO_PIN_SET);

  /*Configure GPIO pin Output Level */
  HAL_GPIO_WritePin(GPIOG, GPS_RESET_Pin|GPS_PWR_Pin, GPIO_PIN_RESET);

  /*Configure GPIO pin Output Level */
  HAL_GPIO_WritePin(GPIOB, DDS_RST_X_Pin|DDS_FQUP_X_Pin|DDS_WCLK_X_Pin|DDS_DATA_X_Pin, GPIO_PIN_RESET);

  /*Configure GPIO pin Output Level */
  HAL_GPIO_WritePin(LCD_PW_GPIO_Port, LCD_PW_Pin, GPIO_PIN_SET);

  /*Configure GPIO pins : DB_LED_Pin BUZZ_Pin */
  GPIO_InitStruct.Pin = DB_LED_Pin|BUZZ_Pin;
  GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
  GPIO_InitStruct.Pull = GPIO_PULLUP;
  GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_MEDIUM;
  HAL_GPIO_Init(GPIOE, &GPIO_InitStruct);

  /*Configure GPIO pins : DDS_RST_Z_Pin DDS_FQUP_Z_Pin DDS_WCLK_Z_Pin DDS_DATA_Z_Pin
                           DC_COIL_Z_Pin DDS_DATA_Y_Pin DDS_WCLK_Y_Pin DDS_FQUP_Y_Pin
                           DDS_RST_Y_Pin */
  GPIO_InitStruct.Pin = DDS_RST_Z_Pin|DDS_FQUP_Z_Pin|DDS_WCLK_Z_Pin|DDS_DATA_Z_Pin
                          |DC_COIL_Z_Pin|DDS_DATA_Y_Pin|DDS_WCLK_Y_Pin|DDS_FQUP_Y_Pin
                          |DDS_RST_Y_Pin;
  GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
  GPIO_InitStruct.Pull = GPIO_PULLUP;
  GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_MEDIUM;
  HAL_GPIO_Init(GPIOF, &GPIO_InitStruct);

  /*Configure GPIO pin : LORA_AUX_Pin */
  GPIO_InitStruct.Pin = LORA_AUX_Pin;
  GPIO_InitStruct.Mode = GPIO_MODE_INPUT;
  GPIO_InitStruct.Pull = GPIO_PULLUP;
  HAL_GPIO_Init(LORA_AUX_GPIO_Port, &GPIO_InitStruct);

  /*Configure GPIO pins : LORA_M1_Pin LORA_M0_Pin */
  GPIO_InitStruct.Pin = LORA_M1_Pin|LORA_M0_Pin;
  GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
  GPIO_InitStruct.Pull = GPIO_PULLUP;
  GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_VERY_HIGH;
  HAL_GPIO_Init(GPIOF, &GPIO_InitStruct);

  /*Configure GPIO pins : DC_COIL_Y_Pin DDS_RST_X_Pin DDS_FQUP_X_Pin DDS_WCLK_X_Pin
                           DDS_DATA_X_Pin DC_COIL_X_Pin */
  GPIO_InitStruct.Pin = DC_COIL_Y_Pin|DDS_RST_X_Pin|DDS_FQUP_X_Pin|DDS_WCLK_X_Pin
                          |DDS_DATA_X_Pin|DC_COIL_X_Pin;
  GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
  GPIO_InitStruct.Pull = GPIO_PULLUP;
  GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_MEDIUM;
  HAL_GPIO_Init(GPIOB, &GPIO_InitStruct);

  /*Configure GPIO pins : GPS_RESET_Pin GPS_PWR_Pin */
  GPIO_InitStruct.Pin = GPS_RESET_Pin|GPS_PWR_Pin;
  GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
  GPIO_InitStruct.Pull = GPIO_PULLUP;
  GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_MEDIUM;
  HAL_GPIO_Init(GPIOG, &GPIO_InitStruct);

  /*Configure GPIO pins : PHASE_X_Pin PHASE_Y_Pin PHASE_Z_Pin */
  GPIO_InitStruct.Pin = PHASE_X_Pin|PHASE_Y_Pin|PHASE_Z_Pin;
  GPIO_InitStruct.Mode = GPIO_MODE_INPUT;
  GPIO_InitStruct.Pull = GPIO_PULLUP;
  HAL_GPIO_Init(GPIOE, &GPIO_InitStruct);

  /*Configure GPIO pin : LCD_PW_Pin */
  GPIO_InitStruct.Pin = LCD_PW_Pin;
  GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
  GPIO_InitStruct.Pull = GPIO_PULLUP;
  GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW;
  HAL_GPIO_Init(LCD_PW_GPIO_Port, &GPIO_InitStruct);

}

/* USER CODE BEGIN 4 */

/* USER CODE END 4 */

/**
  * @brief  This function is executed in case of error occurrence.
  * @retval None
  */
void Error_Handler(void)
{
  /* USER CODE BEGIN Error_Handler_Debug */
  /* User can add his own implementation to report the HAL error return state */

  /* USER CODE END Error_Handler_Debug */
}

#ifdef  USE_FULL_ASSERT
/**
  * @brief  Reports the name of the source file and the source line number
  *         where the assert_param error has occurred.
  * @param  file: pointer to the source file name
  * @param  line: assert_param error line source number
  * @retval None
  */
void assert_failed(uint8_t *file, uint32_t line)
{
  /* USER CODE BEGIN 6 */
  /* User can add his own implementation to report the file name and line number,
     tex: printf("Wrong parameters value: file %s on line %d\r\n", file, line) */
  /* USER CODE END 6 */
}
#endif /* USE_FULL_ASSERT */
