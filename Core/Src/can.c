/* USER CODE BEGIN Header */
/**
 ******************************************************************************
 * @file    can.c
 * @brief   This file provides code for the configuration
 *          of the CAN instances.
 ******************************************************************************
 * @attention
 *
 * Copyright (c) 2026 STMicroelectronics.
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
#include "can.h"

/* USER CODE BEGIN 0 */
#include "myCommand.h"
/* USER CODE END 0 */

CAN_HandleTypeDef hcan;

/* CAN init function */
void MX_CAN_Init(void)
{

  /* USER CODE BEGIN CAN_Init 0 */

  /* USER CODE END CAN_Init 0 */

  /* USER CODE BEGIN CAN_Init 1 */

  /* USER CODE END CAN_Init 1 */
  hcan.Instance = CAN1;
  hcan.Init.Prescaler = 12;
  hcan.Init.Mode = CAN_MODE_NORMAL;
  hcan.Init.SyncJumpWidth = CAN_SJW_2TQ;
  hcan.Init.TimeSeg1 = CAN_BS1_2TQ;
  hcan.Init.TimeSeg2 = CAN_BS2_3TQ;
  hcan.Init.TimeTriggeredMode = DISABLE;
  hcan.Init.AutoBusOff = ENABLE;
  hcan.Init.AutoWakeUp = ENABLE;
  hcan.Init.AutoRetransmission = ENABLE;
  hcan.Init.ReceiveFifoLocked = DISABLE;
  hcan.Init.TransmitFifoPriority = DISABLE;
  if (HAL_CAN_Init(&hcan) != HAL_OK)
  {
    Error_Handler();
  }
  /* USER CODE BEGIN CAN_Init 2 */
  CAN_User_Init();
  // 启动CAN外设
  if (HAL_CAN_Start(&hcan) != HAL_OK)
  {
    Error_Handler();
  }
  // 如果需要中断接收，还需激活通知
  if (HAL_CAN_ActivateNotification(&hcan, CAN_IT_RX_FIFO0_MSG_PENDING) != HAL_OK)
  {
    Error_Handler();
  }
  /* USER CODE END CAN_Init 2 */

}

void HAL_CAN_MspInit(CAN_HandleTypeDef* canHandle)
{

  GPIO_InitTypeDef GPIO_InitStruct = {0};
  if(canHandle->Instance==CAN1)
  {
  /* USER CODE BEGIN CAN1_MspInit 0 */

  /* USER CODE END CAN1_MspInit 0 */
    /* CAN1 clock enable */
    __HAL_RCC_CAN1_CLK_ENABLE();

    __HAL_RCC_GPIOA_CLK_ENABLE();
    /**CAN GPIO Configuration
    PA11     ------> CAN_RX
    PA12     ------> CAN_TX
    */
    GPIO_InitStruct.Pin = GPIO_PIN_11;
    GPIO_InitStruct.Mode = GPIO_MODE_INPUT;
    GPIO_InitStruct.Pull = GPIO_PULLUP;
    HAL_GPIO_Init(GPIOA, &GPIO_InitStruct);

    GPIO_InitStruct.Pin = GPIO_PIN_12;
    GPIO_InitStruct.Mode = GPIO_MODE_AF_PP;
    GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_HIGH;
    HAL_GPIO_Init(GPIOA, &GPIO_InitStruct);

    /* CAN1 interrupt Init */
    HAL_NVIC_SetPriority(USB_LP_CAN1_RX0_IRQn, 3, 0);
    HAL_NVIC_EnableIRQ(USB_LP_CAN1_RX0_IRQn);
  /* USER CODE BEGIN CAN1_MspInit 1 */
  /* USER CODE END CAN1_MspInit 1 */
  }
}

void HAL_CAN_MspDeInit(CAN_HandleTypeDef* canHandle)
{

  if(canHandle->Instance==CAN1)
  {
  /* USER CODE BEGIN CAN1_MspDeInit 0 */

  /* USER CODE END CAN1_MspDeInit 0 */
    /* Peripheral clock disable */
    __HAL_RCC_CAN1_CLK_DISABLE();

    /**CAN GPIO Configuration
    PA11     ------> CAN_RX
    PA12     ------> CAN_TX
    */
    HAL_GPIO_DeInit(GPIOA, GPIO_PIN_11|GPIO_PIN_12);

    /* CAN1 interrupt Deinit */
    HAL_NVIC_DisableIRQ(USB_LP_CAN1_RX0_IRQn);
  /* USER CODE BEGIN CAN1_MspDeInit 1 */

  /* USER CODE END CAN1_MspDeInit 1 */
  }
}

/* USER CODE BEGIN 1 */
void CAN_User_Init(void)
{
  CAN_FilterTypeDef can_filter;
  can_filter.FilterBank = 0;                      // 使用过滤器组0
  can_filter.FilterMode = CAN_FILTERMODE_IDMASK;  // 屏蔽位模式
  can_filter.FilterScale = CAN_FILTERSCALE_32BIT; // 32位宽度
  can_filter.FilterIdHigh = 0x0000;               // 期望的ID高16位，这里设为0表示不关心
  can_filter.FilterIdLow = 0x0000;                // 期望的ID低16位
  can_filter.FilterMaskIdHigh = 0x0000;           // 掩码高16位，0x0000表示对应的ID位不关心
  can_filter.FilterMaskIdLow = 0x0000;            // 掩码低16位，0x0000表示对应的ID位不关心
  can_filter.FilterFIFOAssignment = CAN_RX_FIFO0; // 关联到FIFO0
  can_filter.FilterActivation = ENABLE;           // 激活过滤器

  if (HAL_CAN_ConfigFilter(&hcan, &can_filter) != HAL_OK)
  {
    Error_Handler();
  }
}

CAN_TxHeaderTypeDef CAN_TxHeader = {
    .StdId = 0x00D,
    .ExtId = 0x0000,
    .IDE = CAN_ID_STD,
    .RTR = CAN_RTR_DATA,
    .DLC = 0,
    .TransmitGlobalTime = DISABLE};

uint32_t CAN_TX_Message(uint32_t stdId, uint8_t TxData[], uint8_t length)
{
  uint32_t TxMailboxNumber = 0x00000000U; // 存储本次发送所使用邮箱的邮箱号
  CAN_TxHeader.StdId = stdId;
  CAN_TxHeader.DLC = length;
  int i = 0; // 等待邮箱空闲
  while (HAL_CAN_GetTxMailboxesFreeLevel(&hcan) == 0)
  {
    i++;
    if (i > 10000) // 超时处理，避免死循环
    {
      return 0xFFFFFFFFU; // 返回错误码
    }
  }
  if (HAL_CAN_AddTxMessage(&hcan, &CAN_TxHeader, TxData, &TxMailboxNumber) != HAL_OK)
  {
	  return 0xFFFFFFFFU; // 返回错误码
  }
  return TxMailboxNumber;
}

void HAL_CAN_RxFifo0MsgPendingCallback(CAN_HandleTypeDef *hcan)
{
  CAN_RxHeaderTypeDef rx_header;
  uint8_t rxdata[8];

  // 判断是哪个CAN外设产生的中断
  if (hcan->Instance == CAN1)
  {
    if (HAL_CAN_GetRxMessage(hcan, CAN_RX_FIFO0, &rx_header, rxdata) == HAL_OK)
    {
      /* 接收位移传感器 */
      if (rx_header.StdId == 0x0D)
      {
        if (rxdata[0] != 0x01)
          return;

        CanLctReturnTime=0;
        // 获取位移值
        if (rxdata[1] == 0x01)
        {
          memcpy(&displacement, &rxdata[3], 4);
        }
      }

      /* 接收气压位移传感器 */
      else if (rx_header.StdId == 0x0E)
      {
        if (rxdata[0] != 0x01)
          return;

        CanPrsReturnTime=0;
        if (rxdata[1] == 0x01) // 获取位移值
        {
          memcpy(&airPrs, &rxdata[3], 4);
        }
        if (rxdata[1] == 0x02) // 获取电压值
        {
          memcpy(&airPrsVolt, &rxdata[3], 4);
        }
      }

      /* 接收温度传感器 */
      else if (rx_header.StdId == 0x01)
      {
        if (rxdata[0] != 0x04)
          return;

        CanPt100ReturnTime=0;
        if (rxdata[1] == 0x01) // 获取温度值
        {
          memcpy(&tmpt, &rxdata[3], 4);
        }
      }

      /*接收功率输出传感器数据*/
      else if (rx_header.StdId == 0x0F)
      {
        if (rxdata[0] == 0x02) // 获取风扇开关量
        {
          if (rxdata[1] == 0x1)
          {
            fanBit = rxdata[6];
            fan1State = (fanBit >> 3) & 0x01;
            fan2State = (fanBit >> 2) & 0x01;
            fan3State = (fanBit >> 1) & 0x01;
            fan4State = (fanBit >> 0) & 0x01;
          }
        }
        else if (rxdata[0] == 0x03) // 获取功率输出值
        {
          if (rxdata[1] == 0x1)
          {
            memcpy(&outputValue, &rxdata[3], 4);
          }
        }
        else if (rxdata[0] == 0x04) // 获取功率输出值
        {
          if (rxdata[1] == 0x1)
          {
            uint8_t i = 0;
            i=rxdata[2]-1;
            if(i>4)return;
            memcpy(&power[i], &rxdata[3], 4);
          }
        }
      }
    }
  }
}
/* USER CODE END 1 */
