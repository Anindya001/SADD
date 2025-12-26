/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * @file           : main.h
  * @brief          : Header for main.c file.
  *                   This file contains the common defines of the application.
  ******************************************************************************
  * @attention
  *
  * Copyright (c) 2025 STMicroelectronics.
  * All rights reserved.
  *
  * This software is licensed under terms that can be found in the LICENSE file
  * in the root directory of this software component.
  * If no LICENSE file comes with this software, it is provided AS-IS.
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
#include "stm32u5xx_hal.h"

/* Private includes ----------------------------------------------------------*/
/* USER CODE BEGIN Includes */
#include "stdio.h"
#include "string.h"
#include "stdlib.h"
#include "stm32u5xx_hal_conf.h"
#include "stm32u5xx_it.h"
#include "Ethernet.h"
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

void NM_Init(void);

/* USER CODE END EFP */

/* Private defines -----------------------------------------------------------*/
#define WD_SET_Pin GPIO_PIN_2
#define WD_SET_GPIO_Port GPIOE
#define SRAM_ERR_Pin GPIO_PIN_4
#define SRAM_ERR_GPIO_Port GPIOE
#define WDI_Output_Pin GPIO_PIN_5
#define WDI_Output_GPIO_Port GPIOE
#define WDO_Input_Pin GPIO_PIN_6
#define WDO_Input_GPIO_Port GPIOE
#define Wiz_Reset7_Pin GPIO_PIN_6
#define Wiz_Reset7_GPIO_Port GPIOF
#define Wiz_Reset8_Pin GPIO_PIN_7
#define Wiz_Reset8_GPIO_Port GPIOF
#define Wiz_Reset9_Pin GPIO_PIN_8
#define Wiz_Reset9_GPIO_Port GPIOF
#define Wiz_Reset1_Pin GPIO_PIN_9
#define Wiz_Reset1_GPIO_Port GPIOF
#define Wiz_Reset10_Pin GPIO_PIN_10
#define Wiz_Reset10_GPIO_Port GPIOF
#define Wiz_Reset2_Pin GPIO_PIN_14
#define Wiz_Reset2_GPIO_Port GPIOB
#define Wiz_Reset3_Pin GPIO_PIN_15
#define Wiz_Reset3_GPIO_Port GPIOB
#define Wiz_Reset4_Pin GPIO_PIN_2
#define Wiz_Reset4_GPIO_Port GPIOD
#define Wiz_Reset5_Pin GPIO_PIN_3
#define Wiz_Reset5_GPIO_Port GPIOD
#define Wiz_Reset6_Pin GPIO_PIN_6
#define Wiz_Reset6_GPIO_Port GPIOD
#define DBG_LED_Pin GPIO_PIN_7
#define DBG_LED_GPIO_Port GPIOB

/* USER CODE BEGIN Private defines */

/* USER CODE END Private defines */

#ifdef __cplusplus
}
#endif

#endif /* __MAIN_H */
