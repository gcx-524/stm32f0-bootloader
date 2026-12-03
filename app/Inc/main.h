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
#include "stm32f0xx_hal.h"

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

extern uint8_t		Hand_650[8];
extern uint8_t 	 CAN_TxData_0 [8];		
extern uint8_t 	 CAN_TxData_4[8];
extern uint8_t   Key1Data_down[8];
extern uint8_t   Key1Data_up[8];
extern uint8_t   Key2Data_down[8];
extern uint8_t   Key2Data_up[8];
extern uint8_t   Key3Data_down[8];
extern uint8_t   Key3Data_up[8];
extern uint8_t   Key4Data_down[8];
extern uint8_t   Key4Data_up[8];
extern uint8_t   Key5Data_down[8];
extern uint8_t   Key5Data_up[8];



extern void    FLASH_PageErase(uint32_t PageAddress);

void SystemClock_Config(void);

void test_fpc_tag(void);

unsigned char stm32flash_set_usecount(void);	//20221110
	
unsigned char stm32flash_reset_usecount(void);  //20240117 1002 在1001基础上修改生产手柄次数重置
	
void hand650_info_init(void);

/* Exported functions prototypes ---------------------------------------------*/
void Error_Handler(void);

/* USER CODE BEGIN EFP */

/* USER CODE END EFP */

/* Private defines -----------------------------------------------------------*/

/* USER CODE BEGIN Private defines */

/* USER CODE END Private defines */

#ifdef __cplusplus
}
#endif

#endif /* __MAIN_H */

/************************ (C) COPYRIGHT STMicroelectronics *****END OF FILE****/
