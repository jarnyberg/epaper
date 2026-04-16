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
#define MCU_FAULT_Pin GPIO_PIN_1
#define MCU_FAULT_GPIO_Port GPIOC
#define MCU_HEART_Pin GPIO_PIN_2
#define MCU_HEART_GPIO_Port GPIOC
#define EPAP_CS_N_Pin GPIO_PIN_12
#define EPAP_CS_N_GPIO_Port GPIOB
#define EPAP_SCK_Pin GPIO_PIN_13
#define EPAP_SCK_GPIO_Port GPIOB
#define EPAP_D_C_Pin GPIO_PIN_14
#define EPAP_D_C_GPIO_Port GPIOB
#define EPAP_MOSI_Pin GPIO_PIN_15
#define EPAP_MOSI_GPIO_Port GPIOB
#define EPAP_BUSY_Pin GPIO_PIN_6
#define EPAP_BUSY_GPIO_Port GPIOC
#define EPAP_RST_Pin GPIO_PIN_7
#define EPAP_RST_GPIO_Port GPIOC
#define TMS_Pin GPIO_PIN_13
#define TMS_GPIO_Port GPIOA
#define TCK_Pin GPIO_PIN_14
#define TCK_GPIO_Port GPIOA
#define SWO_Pin GPIO_PIN_3
#define SWO_GPIO_Port GPIOB

/* USER CODE BEGIN Private defines */

/* USER CODE END Private defines */

#ifdef __cplusplus
}
#endif

#endif /* __MAIN_H */
