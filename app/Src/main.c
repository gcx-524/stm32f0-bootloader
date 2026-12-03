/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * @file           : main.c
  * @brief          : Main program body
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
/* Includes ------------------------------------------------------------------*/
#include "main.h"
#include "gpio.h"
#include "spi.h"
#include "can.h"
#include "can_bootloader.h"
#include <string.h>
/* Private includes ----------------------------------------------------------*/
/* USER CODE BEGIN Includes */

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
uint8_t   Key1Data_down[8] = {0x20,0x0,0x0,0x0,0x0,0x0,0x01,0x00};
uint8_t   Key1Data_up[8]   = {0x20,0x0,0x0,0x0,0x0,0x0,0x01,0x01};
/* USER CODE BEGIN PV */

/* USER CODE END PV */

/* Private function prototypes -----------------------------------------------*/

/* USER CODE BEGIN PFP */

/* USER CODE END PFP */

/* Private user code ---------------------------------------------------------*/
/* USER CODE BEGIN 0 */

/* USER CODE END 0 */

/**
  * @brief  The application entry point.
  * @retval int
  */
__IO uint32_t VectorTable[48] __attribute__((at(0x20000000)));
int main(void)
{
	
	uint16_t i;	
	__disable_irq();
	for(i = 0; i < 48; i++)
	{
	   
	  VectorTable[i] = *(__IO uint32_t*)(APP_START_ADDR + (i<<2));

	}

/* Enable the SYSCFG peripheral clock*/

__HAL_RCC_SYSCFG_CLK_ENABLE();

/* Remap SRAM at 0x00000000 */

//SYSCFG_MemoryRemapConfig(SYSCFG_MemoryRemap_SRAM);
__HAL_SYSCFG_REMAPMEMORY_SRAM();

  if(*((uint32_t *)APP_EXE_FLAG_ADDR)==0xFFFFFFFF){
    __align(4) static unsigned char data[4]={0x12,0x34,0x56,0x78};
    HAL_FLASH_Unlock();
    CAN_BOOT_ProgramDatatoFlash(APP_EXE_FLAG_ADDR,data,4);
    HAL_FLASH_Lock();
  }
  __set_PRIMASK(0);//开启总中断
 __enable_irq();
 
	unsigned char key1_st = 0;
	
  HAL_Init();
  SystemClock_Config();
  MX_GPIO_Init();
  MX_CAN_Init();
  CAN_FilterInit();

  while (1)
  {
		//更新程序
    if(CAN1_CanRxMsgFlag){
      CAN1_CanRxMsgFlag = 0;
      CAN_BOOT_ExecutiveCommand(CAN_RxData[CAN_MsgIndex&0x01]);
    }

		//发送key  key1，2，3，4按下互斥
		if(  (KEY1_PUSH == KEY_DOWN) && (!(key1_st))  )
		{
			HAL_Delay(10);
			if(  (HAL_GPIO_ReadPin(GPIOB,KEY1_Pin)==GPIO_PIN_RESET) && (!(key1_st))  )
			{
				TxHeader.StdId = CAN_CMD_ID_SND_KEY;
				HAL_CAN_AddTxMessage(&hcan, &TxHeader, Key1Data_down, &TxMailbox);
				key1_st = 1;
				KEY1_PUSH=UNKNOW;
			}
		}
		else if( (KEY1_PUSH == KEY_UP) && (key1_st == 1) )
		{
			HAL_Delay(10);
			if( (HAL_GPIO_ReadPin(GPIOB,KEY1_Pin)==GPIO_PIN_SET)  && (key1_st == 1) )
			{
				TxHeader.StdId = CAN_CMD_ID_SND_KEY;
				HAL_CAN_AddTxMessage(&hcan, &TxHeader, Key1Data_up, &TxMailbox);
				key1_st = 0;
				KEY1_PUSH=UNKNOW;
			}
		}
		else
		{
			KEY1_PUSH=UNKNOW;	
		}

  }//while(1)
}//main()

/**
  * @brief System Clock Configuration
  * @retval None
  */

void SystemClock_Config(void)
{
  RCC_OscInitTypeDef RCC_OscInitStruct = {0};
  RCC_ClkInitTypeDef RCC_ClkInitStruct = {0};

  /** Initializes the RCC Oscillators according to the specified parameters
  * in the RCC_OscInitTypeDef structure.
  */
  RCC_OscInitStruct.OscillatorType = RCC_OSCILLATORTYPE_HSE;
  RCC_OscInitStruct.HSEState = RCC_HSE_ON;
  RCC_OscInitStruct.PLL.PLLState = RCC_PLL_ON;
  RCC_OscInitStruct.PLL.PLLSource = RCC_PLLSOURCE_HSE;
  RCC_OscInitStruct.PLL.PLLMUL = RCC_PLL_MUL6;
  RCC_OscInitStruct.PLL.PREDIV = RCC_PREDIV_DIV1;
  if (HAL_RCC_OscConfig(&RCC_OscInitStruct) != HAL_OK)
  {
    Error_Handler();
  }
  /** Initializes the CPU, AHB and APB buses clocks
  */
  RCC_ClkInitStruct.ClockType = RCC_CLOCKTYPE_HCLK|RCC_CLOCKTYPE_SYSCLK
                              |RCC_CLOCKTYPE_PCLK1;
  RCC_ClkInitStruct.SYSCLKSource = RCC_SYSCLKSOURCE_PLLCLK;
  RCC_ClkInitStruct.AHBCLKDivider = RCC_SYSCLK_DIV1;
  RCC_ClkInitStruct.APB1CLKDivider = RCC_HCLK_DIV1;

  if (HAL_RCC_ClockConfig(&RCC_ClkInitStruct, FLASH_LATENCY_1) != HAL_OK)
  {
    Error_Handler();
  }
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

/************************ (C) COPYRIGHT STMicroelectronics *****END OF FILE****/
