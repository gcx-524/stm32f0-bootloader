/**
  ******************************************************************************
  * File Name          : CAN.h
  * Description        : This file provides code for the configuration
  *                      of the CAN instances.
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
#ifndef __can_H
#define __can_H
#ifdef __cplusplus
 extern "C" {
#endif

/* Includes ------------------------------------------------------------------*/
#include "main.h"

/* USER CODE BEGIN Includes */

/* USER CODE END Includes */
#define CAN_CMD_ID_REC_MASK					0x300
#define CAN_CMD_ID_REC_SYS					0x421
#define CAN_CMD_ID_REC_KEY5PUSH			0x321
#define	CAN_CMD_ID_REC_CLRC663INIT	0x322
#define CAN_CMD_ID_REC_CLRC663PDOWN 0x312
#define CAN_CMD_ID_REC_GETTAGINFO		0x323	//
//#define CAN_CMD_ID_REC_GETSN				0x323
#define CAN_CMD_ID_REC_SETSN				0x324
#define CAN_CMD_ID_REC_GETCOUNT			0x325
#define CAN_CMD_ID_REC_SETLIMIT			0x326
//#define CAN_CMD_ID_REC_ADDCOUNT			0x326
#define CAN_CMD_ID_REC_CLEARCOUNT		0x316
#define CAN_CMD_ID_REC_GETTIME			0x327
#define CAN_CMD_ID_REC_SETHANDCOUNT		0x328
//#define CAN_CMD_ID_REC_ADDTIME			0x328
//#define CAN_CMD_ID_REC_CLEARTIME		0x318
#define CAN_CMD_ID_REC_RESETHANDCOUNT 0x318//20240117 1002 在1001基础上修改生产手柄次数重置40

#define CAN_CMD_ID_SND_SYS					0x421
#define CAN_CMD_ID_SND_KEY					0x421
#define CAN_CMD_ID_SND_TAGINFO			0x423	//
//#define CAN_CMD_ID_SND_SN						0x423
#define CAN_CMD_ID_SND_TAGINFO_ERR	0x413	//
//#define CAN_CMD_ID_SND_SN_ERR				0x413
#define CAN_CMD_ID_SND_SETSN_SUC		0x424
#define CAN_CMD_ID_SND_SETSN_ERR		0x414
#define CAN_CMD_ID_SND_COUNT				0x425
#define CAN_CMD_ID_SND_COUNT_ERR		0x415
#define CAN_CMD_ID_SND_SETCOUNT_SUC	0x426
#define CAN_CMD_ID_SND_SETCOUNT_ERR	0x416
#define CAN_CMD_ID_SND_TIME					0x427
#define CAN_CMD_ID_SND_TIME_ERR			0x417
#define CAN_CMD_ID_SND_SETTIME_SUC	0x428
#define CAN_CMD_ID_SND_SETTIME_ERR	0x418

/* USER CODE END Private defines */

extern CAN_HandleTypeDef hcan;

extern CAN_TxHeaderTypeDef   TxHeader;
extern CAN_RxHeaderTypeDef   RxHeader[2];
extern uint8_t CAN_MsgIndex;
extern uint32_t TxMailbox;

extern uint8_t	CAN_TxData[8];
extern uint8_t	CAN_RxData[2][8];
extern uint8_t CAN1_CanRxMsgFlag;//接收到更新appCAN数据后的标志

extern uint8_t	CAN_RxCmdData[8];
extern uint32_t CAN_rx_cmd;//接收到主机命令CAN数据后的标志

/* USER CODE BEGIN Private defines */

/* USER CODE END Private defines */

void MX_CAN_Init(void);

void CAN_FilterInit(void);

/* USER CODE BEGIN Prototypes */

/* USER CODE END Prototypes */

#ifdef __cplusplus
}
#endif
#endif /*__ can_H */

/**
  * @}
  */

/**
  * @}
  */

/************************ (C) COPYRIGHT STMicroelectronics *****END OF FILE****/
