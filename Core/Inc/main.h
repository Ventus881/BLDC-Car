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
#define A_SENSE_Pin GPIO_PIN_0
#define A_SENSE_GPIO_Port GPIOA
#define B_SENSE_Pin GPIO_PIN_1
#define B_SENSE_GPIO_Port GPIOA
#define C_SENSE_Pin GPIO_PIN_2
#define C_SENSE_GPIO_Port GPIOA
#define PVDD_SENSE_Pin GPIO_PIN_3
#define PVDD_SENSE_GPIO_Port GPIOA
#define SO1_SENSE_Pin GPIO_PIN_4
#define SO1_SENSE_GPIO_Port GPIOA
#define SO2_SENSE_Pin GPIO_PIN_5
#define SO2_SENSE_GPIO_Port GPIOA
#define JOYSTICK_X_Pin GPIO_PIN_7
#define JOYSTICK_X_GPIO_Port GPIOA
#define JOYSTICK_Y_Pin GPIO_PIN_0
#define JOYSTICK_Y_GPIO_Port GPIOB
#define DRV8301_nOCTW_Pin GPIO_PIN_13
#define DRV8301_nOCTW_GPIO_Port GPIOB
#define DRV8301_nFAULT_Pin GPIO_PIN_14
#define DRV8301_nFAULT_GPIO_Port GPIOB
#define DRV8301_PWRGD_Pin GPIO_PIN_15
#define DRV8301_PWRGD_GPIO_Port GPIOB
#define DRV8301_DC_CAL_Pin GPIO_PIN_11
#define DRV8301_DC_CAL_GPIO_Port GPIOC
#define DRV8301_EN_GATE_Pin GPIO_PIN_12
#define DRV8301_EN_GATE_GPIO_Port GPIOC
#define DRV8301_CS_Pin GPIO_PIN_2
#define DRV8301_CS_GPIO_Port GPIOD
#define NRF_CS_Pin GPIO_PIN_6
#define NRF_CS_GPIO_Port GPIOB
#define NRF_CE_Pin GPIO_PIN_7
#define NRF_CE_GPIO_Port GPIOB

/* USER CODE BEGIN Private defines */

/* USER CODE END Private defines */

#ifdef __cplusplus
}
#endif

#endif /* __MAIN_H */
