/**
  ******************************************************************************
  * File Name          : gpio.h
  * Description        : This file contains all the functions prototypes for
  *                      the gpio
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

/* Define to prevent recursive inclusion -------------------------------------*/
#ifndef __gpio_H
#define __gpio_H
#ifdef __cplusplus
 extern "C" {
#endif

/* Includes ------------------------------------------------------------------*/
#include "main.h"

/* USER CODE BEGIN Includes */


#define KEY1_Pin GPIO_PIN_1
#define KEY1_GPIO_Port GPIOB
#define KEY1_EXTI_IRQn EXTI0_1_IRQn
#define KEY2_Pin GPIO_PIN_2
#define KEY2_GPIO_Port GPIOB
#define KEY2_EXTI_IRQn EXTI2_3_IRQn
#define KEY3_Pin GPIO_PIN_8
#define KEY3_GPIO_Port GPIOA
#define KEY3_EXTI_IRQn EXTI4_15_IRQn
#define KEY4_Pin GPIO_PIN_9
#define KEY4_GPIO_Port GPIOA
#define KEY4_EXTI_IRQn EXTI4_15_IRQn
#define KEY5_Pin GPIO_PIN_10
#define KEY5_GPIO_Port GPIOA
#define KEY5_EXTI_IRQn EXTI4_15_IRQn



typedef enum {
	UNKNOW = 0,
	KEY_DOWN,
	KEY_UP
}K_stats;
/* USER CODE END Includes */

/* USER CODE BEGIN Private defines */

/* USER CODE END Private defines */


extern K_stats KEY1_PUSH;
extern K_stats KEY2_PUSH;
extern K_stats KEY3_PUSH;
extern K_stats KEY4_PUSH;
extern K_stats KEY5_PUSH;



void MX_GPIO_Init(void);
void KEY3Output(void);
void KEY3Intput(void);
void KEY4Output(void);
void KEY4Intput(void);
/* USER CODE BEGIN Prototypes */

/* USER CODE END Prototypes */

#ifdef __cplusplus
}
#endif
#endif /*__ pinoutConfig_H */

/**
  * @}
  */

/**
  * @}
  */

/************************ (C) COPYRIGHT STMicroelectronics *****END OF FILE****/
