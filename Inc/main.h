/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * @file           : main.h
  * @brief          : Header for main.c file.
  *                   This file contains the common defines of the application.
  ******************************************************************************
  * @attention
  *
  * <h2><center>&copy; Copyright (c) 2020 STMicroelectronics.
  * All rights reserved.</center></h2>
  *
  * This software component is licensed by ST under BSD 3-Clause license,
  * the "License"; You may not use this file except in compliance with the
  * License. You may obtain a copy of the License at:
  *                        opensource.org/licenses/BSD-3-Clause
  *
  ******************************************************************************
  */
/* USER CODE END Header */

/* Define to prevent recursive inclusion -------------------------------------*/
#ifndef __MAIN_H
#define __MAIN_H

#ifdef __cplusplus
extern "C" {
#endif

/* Includes ------------------------------------------------------------------*/
#include "stm32f4xx_hal.h"

/* Private includes ----------------------------------------------------------*/
/* USER CODE BEGIN Includes */

/* USER CODE END Includes */

/* Exported types ------------------------------------------------------------*/
/* USER CODE BEGIN ET */

/* USER CODE END ET */

/* Exported constants --------------------------------------------------------*/
/* USER CODE BEGIN EC */

/* USER CODE END EC */

/* Exported macro ------------------------------------------------------------*/
/* USER CODE BEGIN EM */

/* USER CODE END EM */

/* Exported functions prototypes ---------------------------------------------*/
void Error_Handler(void);

/* USER CODE BEGIN EFP */

/* USER CODE END EFP */

/* Private defines -----------------------------------------------------------*/
#define DB_LED_Pin GPIO_PIN_2
#define DB_LED_GPIO_Port GPIOE
#define BUZZ_Pin GPIO_PIN_3
#define BUZZ_GPIO_Port GPIOE
#define DDS_RST_Z_Pin GPIO_PIN_1
#define DDS_RST_Z_GPIO_Port GPIOF
#define DDS_FQUP_Z_Pin GPIO_PIN_2
#define DDS_FQUP_Z_GPIO_Port GPIOF
#define DDS_WCLK_Z_Pin GPIO_PIN_3
#define DDS_WCLK_Z_GPIO_Port GPIOF
#define DDS_DATA_Z_Pin GPIO_PIN_4
#define DDS_DATA_Z_GPIO_Port GPIOF
#define DC_COIL_Z_Pin GPIO_PIN_5
#define DC_COIL_Z_GPIO_Port GPIOF
#define LORA_AUX_Pin GPIO_PIN_8
#define LORA_AUX_GPIO_Port GPIOF
#define LORA_M1_Pin GPIO_PIN_9
#define LORA_M1_GPIO_Port GPIOF
#define LORA_M0_Pin GPIO_PIN_10
#define LORA_M0_GPIO_Port GPIOF
#define DC_COIL_Y_Pin GPIO_PIN_1
#define DC_COIL_Y_GPIO_Port GPIOB
#define DDS_DATA_Y_Pin GPIO_PIN_11
#define DDS_DATA_Y_GPIO_Port GPIOF
#define DDS_WCLK_Y_Pin GPIO_PIN_12
#define DDS_WCLK_Y_GPIO_Port GPIOF
#define DDS_FQUP_Y_Pin GPIO_PIN_13
#define DDS_FQUP_Y_GPIO_Port GPIOF
#define DDS_RST_Y_Pin GPIO_PIN_14
#define DDS_RST_Y_GPIO_Port GPIOF
#define GPS_RESET_Pin GPIO_PIN_0
#define GPS_RESET_GPIO_Port GPIOG
#define GPS_PWR_Pin GPIO_PIN_1
#define GPS_PWR_GPIO_Port GPIOG
#define PHASE_X_Pin GPIO_PIN_13
#define PHASE_X_GPIO_Port GPIOE
#define PHASE_Y_Pin GPIO_PIN_14
#define PHASE_Y_GPIO_Port GPIOE
#define PHASE_Z_Pin GPIO_PIN_15
#define PHASE_Z_GPIO_Port GPIOE
#define DDS_RST_X_Pin GPIO_PIN_11
#define DDS_RST_X_GPIO_Port GPIOB
#define DDS_FQUP_X_Pin GPIO_PIN_12
#define DDS_FQUP_X_GPIO_Port GPIOB
#define DDS_WCLK_X_Pin GPIO_PIN_13
#define DDS_WCLK_X_GPIO_Port GPIOB
#define DDS_DATA_X_Pin GPIO_PIN_14
#define DDS_DATA_X_GPIO_Port GPIOB
#define DC_COIL_X_Pin GPIO_PIN_15
#define DC_COIL_X_GPIO_Port GPIOB
#define LCD_PW_Pin GPIO_PIN_8
#define LCD_PW_GPIO_Port GPIOC
#define DEBUG_RX_U4_Pin GPIO_PIN_10
#define DEBUG_RX_U4_GPIO_Port GPIOC
#define DEBUG_TX_U4_Pin GPIO_PIN_11
#define DEBUG_TX_U4_GPIO_Port GPIOC
/* USER CODE BEGIN Private defines */

#define PAGE_0	0
#define PAGE_1	1
#define PAGE_2	2
#define PAGE_3	3
#define PAGE_4	4


#define	PHASE_X HAL_GPIO_ReadPin(PHASE_X_GPIO_Port, PHASE_X_Pin)
#define	PHASE_Y HAL_GPIO_ReadPin(PHASE_X_GPIO_Port, PHASE_Y_Pin)
#define	PHASE_Z HAL_GPIO_ReadPin(PHASE_X_GPIO_Port, PHASE_Z_Pin)

#define DC_COIL_X_0() HAL_GPIO_WritePin(DC_COIL_X_GPIO_Port,DC_COIL_X_Pin,GPIO_PIN_RESET)
#define DC_COIL_X_1() HAL_GPIO_WritePin(DC_COIL_X_GPIO_Port,DC_COIL_X_Pin,GPIO_PIN_SET)
#define DC_COIL_Y_0() HAL_GPIO_WritePin(DC_COIL_Y_GPIO_Port,DC_COIL_Y_Pin,GPIO_PIN_RESET)
#define DC_COIL_Y_1() HAL_GPIO_WritePin(DC_COIL_Y_GPIO_Port,DC_COIL_Y_Pin,GPIO_PIN_SET)
#define DC_COIL_Z_0() HAL_GPIO_WritePin(DC_COIL_Z_GPIO_Port,DC_COIL_Z_Pin,GPIO_PIN_RESET)
#define DC_COIL_Z_1() HAL_GPIO_WritePin(DC_COIL_Z_GPIO_Port,DC_COIL_Z_Pin,GPIO_PIN_SET)

/* USER CODE END Private defines */

#ifdef __cplusplus
}
#endif

#endif /* __MAIN_H */
