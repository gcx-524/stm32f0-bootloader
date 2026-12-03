/**
  ******************************************************************************
  * @file    can_bootloader.c
  * $Author: wdluo $
  * $Revision: 17 $
  * $Date:: 2026-07-06 11:16:48 +0800 #$
  * @brief   基于CAN总线的Bootloader程序.
  ******************************************************************************
  * @attention
  *
  *<h3><center>&copy; Copyright 2009-2012, ViewTool</center>
  *<center><a href="http:\\www.viewtool.com">http://www.viewtool.com</a></center>
  *<center>All Rights Reserved</center></h3>
  * 
  ******************************************************************************
  */
/* Includes ------------------------------------------------------------------*/
#include "main.h"
#include "can_bootloader.h"
#include "crc16.h"
#include "stm32f0xx_hal.h"
#include "stm32f0xx_hal_def.h"

/* Private typedef -----------------------------------------------------------*/
typedef  void (*pFunction)(void);

/* Private define ------------------------------------------------------------*/

/* Base address of the Flash sectors */

 #define PAGE_SIZE                         (0x400)    /* 1 Kbyte */
 #define FLASH_SIZE                        (0x5000)  /* 20 KBytes */
extern uint8_t  CAN_TxData[8];
extern 	CAN_TxHeaderTypeDef   TxHeader;
extern 	CAN_HandleTypeDef hcan;
extern uint32_t TxMailbox;

void delay_ms(uint16_t time)
{
   uint16_t i=0;
   while(time--)
   {
      i=1200; 
      while(i--) ;    
   }
}
/* Private macro --------------------------
-----------------------------------*/
/* Private variables ---------------------------------------------------------*/
/* Private function prototypes -----------------------------------------------*/
/* Private functions ---------------------------------------------------------*/

/**
  * @brief  获取CAN节点地址，该函数根据自己的实际情况进行修改
  * @param  None
  * @retval 节点地址
  */
uint8_t GetNAD(void)
{
	return 0x4A;
}

/**
  * @brief  将数据烧写到指定地址的Flash中 。
  * @param  Address Flash起始地址。
  * @param  Data 数据存储区起始地址。
  * @param  DataNum 数据字节数。
  * @retval 数据烧写状态。
  */
HAL_StatusTypeDef CAN_BOOT_ProgramDatatoFlash(uint32_t StartAddress,uint8_t *pData,uint32_t DataNum) 
{
  HAL_StatusTypeDef FLASHStatus =  HAL_OK ;

  uint32_t i;

  if(StartAddress<APP_EXE_FLAG_ADDR)
	{
    return HAL_ERROR;
  }
   /* Clear All pending(挂起) flags */
  __HAL_FLASH_CLEAR_FLAG(FLASH_FLAG_EOP | FLASH_FLAG_PGERR | FLASH_FLAG_WRPERR);	

  for(i=0;i<(DataNum>>2);i++)
  {
    //FLASHStatus = FLASH_ProgramWord(StartAddress, *((uint32_t*)pData));
		 HAL_FLASH_Program(FLASH_TYPEPROGRAM_WORD, StartAddress, *((uint32_t*)pData));
		 
    if (FLASHStatus == HAL_OK){
      StartAddress += 4;
      pData += 4;
    }else{ 
      return FLASHStatus;
    }
  }
  return	FLASHStatus;
}
/**
  * @brief  擦出指定扇区区间的Flash数据 。
  * @param  StartPage 起始扇区地址
  * @param  EndPage 结束扇区地址
  * @retval 扇区擦出状态  
  */
	HAL_StatusTypeDef FLASHStatus =  HAL_OK ;
 HAL_StatusTypeDef CAN_BOOT_ErasePage(uint32_t StartPageAddr,uint32_t EndPageAddr)
{

	FLASH_EraseInitTypeDef flash;
	uint32_t pageError;
	HAL_FLASH_Unlock();
	delay_ms(2000);
	flash.TypeErase=FLASH_TYPEERASE_PAGES;
	flash.PageAddress=StartPageAddr;
	flash.NbPages=(EndPageAddr-StartPageAddr)/1024+1;

	FLASHStatus = HAL_FLASHEx_Erase(&flash, &pageError);
	HAL_FLASH_Lock();
	return  FLASHStatus;
}

/**
  * @brief  控制程序跳转到指定位置开始执行
  * @param  Addr 程序执行地址。
  * @retval 程序跳转状态。
  */
void CAN_BOOT_JumpToApplication(uint32_t Addr)
{
  static pFunction Jump_To_Application;
  __IO uint32_t JumpAddress; 
  /* Test if user code is programmed starting from address "ApplicationAddress" */
  if (((*(__IO uint32_t*)Addr) & 0x2FFE0000 ) == 0x20000000)
  { 
    /* Jump to user application */
    JumpAddress = *(__IO uint32_t*) (Addr + 4);
    Jump_To_Application = (pFunction) JumpAddress;
    __set_PRIMASK(1);//关闭所有中断
    /* Initialize user application's Stack Pointer */
    __set_MSP(*(__IO uint32_t*)Addr);
    Jump_To_Application();
  }
}


/**
  * @brief  执行主机下发的命令
  * @param  pRxMessage CAN总线消息
  * @retval 无  uint8_t       CAN_RxData
  */
void CAN_BOOT_ExecutiveCommand( uint8_t   *CAN_RxData)
{
 // CanTxMsg TxMessage;
  uint8_t ret,i;
	uint8_t *pData;
	uint8_t PCI =CAN_RxData[1];
	uint8_t SID=0xFF;
	uint8_t CMD=0xFF;
	static uint8_t OLD_CMD = 0xFF;
  uint16_t crc_data;
  static uint8_t CF_Index=1;
  static uint32_t start_addr = APP_START_ADDR;
  static uint32_t data_size=0;
  static uint32_t data_index=0;
	static uint32_t addr_offset=0;
  __align(4) static uint8_t	data_temp[1024];
#if ENCRYPT
	const char *pKey="123456789abcdefggdfrthfgdfgefsse";
	static uint8_t chainCipherBlock[16]={0};
	static uint8_t encrypt_init_flag = 0;
#endif
	//根据消息获取SID和CMD
	if((PCI&0xF0)==0x00){
		SID = CAN_RxData[2];
		CMD = CAN_RxData[3];
	}else if((PCI&0xF0)==0x10){
		SID = CAN_RxData[3];
		CMD = CAN_RxData[4];
	}
	TxHeader.DLC = 8;
	if(MSG_ID_TYPE == 0)
	{
		TxHeader.StdId = MSG_SEND_ID;
		TxHeader.IDE = CAN_ID_STD;
	}
	else{
	TxHeader.ExtId = MSG_SEND_ID;
	TxHeader.IDE = CAN_ID_EXT;
	}
	TxHeader.RTR = CAN_RTR_DATA;
	TxHeader.TransmitGlobalTime = DISABLE;	

  CAN_TxData[0] = GetNAD();
  
	
	
	
	//解析命令
	switch(CMD)
	{
		case CMD_GET_FW_INFO:
			OLD_CMD = CMD_GET_FW_INFO;
		CAN_TxData[1] = 0x06;
		CAN_TxData[2] = SID+0x40;
		CAN_TxData[3] = FW_TYPE;
		CAN_TxData[4] = 0;//固件版本号 Major
		CAN_TxData[5] = 0;//固件版本号 Minor
		CAN_TxData[6] = 0;//固件版本号 Revision
		CAN_TxData[7] = 5;//固件版本号 Build
		HAL_CAN_AddTxMessage(&hcan, &TxHeader, CAN_TxData, &TxMailbox);
			break;
		case CMD_ENTER_BOOT:
			OLD_CMD = CMD_ENTER_BOOT;
			//在BOOT程序中不需要执行任何操作，在APP程序中则需要擦除APP运行标志后跳转到BOOT执行或者软件复位程序
			if(FW_TYPE == FW_TYPE_APP){
				HAL_FLASH_Unlock();
				CAN_BOOT_ErasePage(APP_EXE_FLAG_ADDR,APP_EXE_FLAG_ADDR);//擦除写入到Flash中的APP执行标志，复位运行后，即可执行Bootloader程序
				HAL_FLASH_Lock();
				__set_PRIMASK(1);//关闭所有中断
				NVIC_SystemReset();
			}
			break;
		case CMD_ERASE_APP:
			OLD_CMD = CMD_ERASE_APP;
			if(FW_TYPE == FW_TYPE_APP){//APP中不能执行擦除APP的操作
				CAN_TxData[1] = 0x06;
				CAN_TxData[2] = SID+0x40;
				CAN_TxData[3] = CAN_BOOT_ERR_ERASE_IN_APP;
			}else{
				
				CAN_TxData[1] = 0x06;
				CAN_TxData[2] = SID+0x40;
				uint32_t EraseSize = (CAN_RxData[4]<<24)|(CAN_RxData[5]<<16)|(CAN_RxData[6]<<8)|(CAN_RxData[7]<<0);
				//__set_PRIMASK(1);
				__disable_irq();
				HAL_FLASH_Unlock();
				ret = CAN_BOOT_ErasePage(APP_EXE_FLAG_ADDR,APP_START_ADDR+EraseSize);
				 HAL_FLASH_Lock();	
				//__set_PRIMASK(0);
				__enable_irq();
				if(ret==0){
					CAN_TxData[3] = CAN_BOOT_ERR_SUCCESS;
				}else{
					CAN_TxData[3] = CAN_BOOT_ERR_ERASE;
				}
			}
			CAN_TxData[4] = 0xFF;CAN_TxData[5] = 0xFF;CAN_TxData[6] = 0xFF;CAN_TxData[7] = 0xFF;
		HAL_CAN_AddTxMessage(&hcan, &TxHeader, CAN_TxData, &TxMailbox);
			break;
		case CMD_SET_ADDR_OFFSET:
			OLD_CMD = CMD_SET_ADDR_OFFSET;
			CAN_TxData[1] = 0x06;
			CAN_TxData[2] = SID+0x40;
			if(FW_TYPE == FW_TYPE_APP){
				CAN_TxData[3] = CAN_BOOT_ERR_WRITE_IN_APP;
				CAN_TxData[4] = 0xFF;CAN_TxData[5] = 0xFF;CAN_TxData[6] = 0xFF;CAN_TxData[7] = 0xFF;
			}else{
				data_size = 0;
				data_index = 0;
				addr_offset = (CAN_RxData[4]<<24)|(CAN_RxData[5]<<16)|(CAN_RxData[6]<<8)|(CAN_RxData[7]<<0);
				start_addr = addr_offset+APP_START_ADDR;
				if(start_addr<APP_START_ADDR){
					CAN_TxData[3] = CAN_BOOT_ERR_WRITE_OUTRANGE;
				}else{
					uint16_t buffer_len=sizeof(data_temp);
					CAN_TxData[3] = CAN_BOOT_ERR_SUCCESS;
					CAN_TxData[4] = buffer_len>>8;
					CAN_TxData[5] = buffer_len&0xFF;
					CAN_TxData[6] = 0xFF;CAN_TxData[7] = 0xFF;
				}
			}
		HAL_CAN_AddTxMessage(&hcan, &TxHeader, CAN_TxData, &TxMailbox);
			break;
		case CMD_TRAN_DATA:
			OLD_CMD = CMD_TRAN_DATA;
			if((OLD_CMD == CMD_TRAN_DATA)||(OLD_CMD == CMD_SET_ADDR_OFFSET)){
				if((PCI&0xF0)==0x00){
					data_size = (PCI&0xF)-2;
					pData = &CAN_RxData[4];
					while(data_index<data_size){
						data_temp[data_index++] = *pData++;
					}
				}else if((PCI&0xF0)==0x10){
					CF_Index = 1;
					data_size = (((PCI&0xF)<<8)|CAN_RxData[2])-2;
					pData = &CAN_RxData[5];
					for(i=0;i<3;i++){
						data_temp[data_index++] = *pData++;
					}
				}
			}
			break;
		case CMD_WRITE_DATA:
			OLD_CMD = CMD_WRITE_DATA;
			CAN_TxData[1] = 0x06;
			CAN_TxData[2] = SID+0x40;
			if(FW_TYPE == FW_TYPE_APP){
				CAN_TxData[3] = CAN_BOOT_ERR_WRITE_IN_APP;
				CAN_TxData[4] = 0xFF;CAN_TxData[5] = 0xFF;CAN_TxData[6] = 0xFF;CAN_TxData[7] = 0xFF;
			}else{
				crc_data = (CAN_RxData[4]<<8)|(CAN_RxData[5]<<0);
				if((data_size != data_index)||(crc_data != crc16_ccitt(data_temp,data_index))){
					CAN_TxData[3] = CAN_BOOT_ERR_TRAN_CRC;
				}else{
					__set_PRIMASK(1);
					HAL_FLASH_Unlock();
					ret = CAN_BOOT_ProgramDatatoFlash(start_addr,data_temp,data_size);
					HAL_FLASH_Lock();	
					__set_PRIMASK(0);
					if(ret==0){
             crc_data = crc16_ccitt((const unsigned char*)(data_temp),data_size);
						//再次对写入Flash中的数据进行CRC校验，确保写入Flash的数据无误
						if(crc_data!=crc16_ccitt((const unsigned char*)(start_addr),data_size)){
							CAN_TxData[3] = CAN_BOOT_ERR_WRITE_CRC;
						}else{
							CAN_TxData[3] = CAN_BOOT_ERR_SUCCESS;
						}
					}else{
						CAN_TxData[3] = CAN_BOOT_ERR_WRITE;
					}
				}
			}
			CAN_TxData[4] = 0xFF;CAN_TxData[5] = 0xFF;CAN_TxData[6] = 0xFF;CAN_TxData[7] = 0xFF;
		HAL_CAN_AddTxMessage(&hcan, &TxHeader, CAN_TxData, &TxMailbox);
			break;
		case CMD_ENTER_APP:
			OLD_CMD = CMD_ENTER_APP;
			if(FW_TYPE == FW_TYPE_BOOT){
				if((*((uint32_t *)APP_START_ADDR)!=0xFFFFFFFF)){
					CAN_BOOT_JumpToApplication(APP_START_ADDR);
				}
			}
			break;
		case 0xFF:
			if(OLD_CMD == CMD_TRAN_DATA){
				if(((PCI&0xF0)==0x20)&&((CF_Index&0xF)==(PCI&0xF))){
					CF_Index++;
					pData = &CAN_RxData[2];
					if((data_index+6)<=data_size){
						for(i=0;i<6;i++){
							data_temp[data_index++] = *pData++;
						}
					}else{
						while(data_index<data_size){
							data_temp[data_index++] = *pData++;
						}
					}
				}
			}
			break;
		default:
			break;
	}
}
/*********************************END OF FILE**********************************/

