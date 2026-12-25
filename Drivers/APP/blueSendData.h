#ifndef __BLUEDATASEND_H
#define __BLUEDATASEND_H

#include "stdint.h"

typedef enum
{
    FAST_SEND_IDLE = 0,
    FAST_SEND_HEADER_STR,   /* 5.2 表头字符（可能多帧） */
    FAST_SEND_HEADER_PARAM, /* 5.3 表头参数（可能多帧） */
    FAST_SEND_DATA,         /* 5.4 二进制数据（多帧串行） */
    FAST_SEND_TRANSFER_END, /* 5.5 传输完成（发送中） */
    FAST_WAIT_FINAL_ACK,    /* 等待最终 0xFF / 0x03 */
    FAST_DONE,
    FAST_FAILED
} ESP32SendState_t;

typedef enum
{
    FAST_READY = 0,
    FAST_WAIT_ACK,
    FAST_RETRY_DELAY
} FastSendPhase_t;

typedef struct TestSet_t
{
    int16_t *array0; // 数据数组0
    int16_t *array1; // 数据数组1
    int16_t *array2; // 数据数组2
    int16_t *array3; // 数据数组3
    int16_t *array4; // 数据数组4
    int16_t *array5; // 数据数组0
    int16_t *array6; // 数据数组1
    int16_t *array7; // 数据数组2
    int16_t *array8; // 数据数组3
    int16_t *array9; // 数据数组4

    ESP32SendState_t fastSendState;
    uint32_t phaseStartMs;
    uint8_t retryCount;
    FastSendPhase_t phase;
    uint8_t frameNumber;
    int16_t *finalCount;                    // 数据个数
    uint16_t packetSendCount;               // 数据包需发送次数
    uint16_t packetTotalSendCount;          // 数据包需发送总次数
    void (*sendPacket)(struct TestSet_t *); // 发送数据函数指针
    void (*sendTitle)(struct TestSet_t *);                // 发送标题函数指针
    void (*sendHeaderParam)(struct TestSet_t *);          // 发送标题函数指针
    void (*sendTransferFinish)(struct TestSet_t *);      // 发送标题函数指针
    uint8_t finish;                         // 完成
} TestSet_t;
enum
{
    PARAM_INT,         // 整形
    PARAM_LONGLONGINT, // 长整形
    PARAM_FLOAT,       // 浮点型
    PARAM_DOUBLE,      // 浮点型
};


extern uint8_t transferGroup; // 发送组数
extern TestSet_t myFastTestSet[20];

void TS009TestSetAssignmentInit();

void fastSendDataInit(TestSet_t *set);

void fastBlueSendData();

#endif