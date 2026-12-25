#include "blueSendData.h"
#include "esp32.h"
#include "string.h"
#include "Screen.h"
#include "ScreenHeader.h"
#include "TS009_Exeperiment.h"

uint8_t PacketRowNumber = 5; // 每个数据包发5行数据
TestSet_t myFastTestSet[20];
uint8_t transferGroup = 0; // 发送组数

/*              快速发送           */

void fastBlueSendTitle(TestSet_t *set)
{
    static const uint8_t xuhao[] = "序号";
    static const uint8_t V_UTF_8[] = "体积(mL)";
    static const uint8_t Tmpt_UTF_8[] = "温度(℃)";
    static const uint8_t P_UTF_8[] = "气压(kPa)";

    uint8_t sendCount = 0;
    uint8_t strLength = 0;
    uint8_t blueSendBuffer[200];

    blueSendBuffer[sendCount++] = set->frameNumber; // 帧号
    // 第一列序号
    blueSendBuffer[sendCount++] = 0x31; // 第一列
    blueSendBuffer[sendCount++] = 0x2C; // 分隔符
    strLength = sizeof(xuhao);
    memcpy(&blueSendBuffer[sendCount], xuhao, strLength);
    sendCount += strLength;
    blueSendBuffer[sendCount++] = 0x2C; // 分隔符

    // 第二列电流
    blueSendBuffer[sendCount++] = 0x32; // 第二列
    blueSendBuffer[sendCount++] = 0x2C; // 分隔符
    strLength = sizeof(V_UTF_8);
    memcpy(&blueSendBuffer[sendCount], V_UTF_8, strLength);
    sendCount += strLength;
    blueSendBuffer[sendCount++] = 0x2C; // 分隔符

    // 第三列X
    blueSendBuffer[sendCount++] = 0x33; // 第三列
    blueSendBuffer[sendCount++] = 0x2C; // 分隔符
    strLength = sizeof(Tmpt_UTF_8);
    memcpy(&blueSendBuffer[sendCount], Tmpt_UTF_8, strLength);
    sendCount += strLength;
    blueSendBuffer[sendCount++] = 0x2C; // 分隔符

    // 第4列b
    blueSendBuffer[sendCount++] = 0x34; // 第4列
    blueSendBuffer[sendCount++] = 0x2C; // 分隔符
    strLength = sizeof(P_UTF_8);
    memcpy(&blueSendBuffer[sendCount], P_UTF_8, strLength);
    sendCount += strLength;
    // 最后没有分隔符

    stm32_to_esp32_data(0x51, blueSendBuffer, sendCount, esp32_ble); // 发送标题文字
}

void sendHeaderParam(TestSet_t *set)
{
    uint8_t blueSendBuffer[100];
    uint16_t sendCount = 0;
    blueSendBuffer[sendCount++] = set->frameNumber;

    // 第1列序号
    blueSendBuffer[sendCount++] = 1;           // 第一列
    blueSendBuffer[sendCount++] = PARAM_FLOAT; // 浮点型
    blueSendBuffer[sendCount++] = 0;           // 小数点位数

    // 第2列电流
    blueSendBuffer[sendCount++] = 2;           // 第一列
    blueSendBuffer[sendCount++] = PARAM_FLOAT; // 浮点型
    blueSendBuffer[sendCount++] = 2;           // 小数点位数

    // 第3列X
    blueSendBuffer[sendCount++] = 3;           // 第一列
    blueSendBuffer[sendCount++] = PARAM_FLOAT; // 浮点型
    blueSendBuffer[sendCount++] = 2;           // 小数点位数

    // 第4列Y
    blueSendBuffer[sendCount++] = 4;           // 第一列
    blueSendBuffer[sendCount++] = PARAM_FLOAT; // 浮点型
    blueSendBuffer[sendCount++] = 1;           // 小数点位数


    stm32_to_esp32_data(0x52, blueSendBuffer, sendCount, esp32_ble); // 发送标题文字
}

void fastSendData(TestSet_t *set)
{
    uint8_t blueSendBuffer[300];
    uint16_t sendCount = 0;
    float value;

    blueSendBuffer[sendCount++] = set->frameNumber;
    // 不需要发包条件需补充
    if (set->packetSendCount + 1 < set->packetTotalSendCount) // 如果不是最后一包
    {
        for (uint16_t i = set->packetSendCount * PacketRowNumber; i < (set->packetSendCount + 1) * PacketRowNumber; i++)
        {
            value = i + 1.0;
            memcpy(&blueSendBuffer[sendCount], &value, 4);
            sendCount += 4;

            value = set->array1[i] / 100.0;
            memcpy(&blueSendBuffer[sendCount], &value, 4);
            sendCount += 4;

            value = set->array2[i] / 100.0;
            memcpy(&blueSendBuffer[sendCount], &value, 4);
            sendCount += 4;

            value = set->array3[i] / 10.0;
            memcpy(&blueSendBuffer[sendCount], &value, 4);
            sendCount += 4;
        }
    }
    else if (set->packetSendCount + 1 == set->packetTotalSendCount) // 如果是最后一包
    {
        for (uint16_t i = set->packetSendCount * PacketRowNumber; i < set->finalCount[0]; i++)
        {
            value = i + 1.0;
            memcpy(&blueSendBuffer[sendCount], &value, 4);
            sendCount += 4;

            value = set->array1[i] / 100.0;
            memcpy(&blueSendBuffer[sendCount], &value, 4);
            sendCount += 4;

            value = set->array2[i] / 100.0;
            memcpy(&blueSendBuffer[sendCount], &value, 4);
            sendCount += 4;

            value = set->array3[i] / 10.0;
            memcpy(&blueSendBuffer[sendCount], &value, 4);
            sendCount += 4;
        }
    }

    stm32_to_esp32_data(0x53, blueSendBuffer, sendCount, esp32_ble); // 发送标题文字
}

void sendTransferFinish(TestSet_t *set)
{
    uint8_t blueSendBuffer[10];
    uint8_t sendCount = 0;
    blueSendBuffer[sendCount++] = set->frameNumber;
    stm32_to_esp32_data(0x55, blueSendBuffer, sendCount, esp32_ble); // 发送标题文字
}

#define FAST_ACK_TIMEOUT_MS 5000U // 每次发送后最多等待 5 秒应答
#define FAST_BUF_RETRY_MS    200U // 对端缓冲区满时，等待 200 毫秒再重发
#define FAST_MAX_RETRIES       5U // 每帧最多重发 5 次，含首次发送共 6 次

// 首发和重发都从这里进入。只发送当前帧，帧号和数据包索引保持不变。
static void fastSendCurrentFrame(TestSet_t *set)
{
    // 先清除旧应答，记录本次发送的起始时间。每次重发都有完整的等待时间。
    ackStatus = ACK_WAIT_RETURN;
    set->phase = FAST_WAIT_ACK;
    set->phaseStartMs = HAL_GetTick();

    // fastSendState 决定发送哪种内容，具体的打包函数在 EMS506TestSetAssignmentInit 中绑定。
    switch (set->fastSendState)
    {
    case FAST_SEND_HEADER_STR:
        set->sendTitle(set);
        break;
    case FAST_SEND_HEADER_PARAM:
        set->sendHeaderParam(set);
        break;
    case FAST_SEND_DATA:
        set->sendPacket(set);
        break;
    case FAST_SEND_TRANSFER_END:
        set->sendTransferFinish(set);
        break;
    default:
        set->fastSendState = FAST_FAILED;
        break;
    }
}

// 主循环反复调用本函数，每次只推进一步，等待期间主循环仍可接收应答和处理屏幕事件。
// fastSendState 表示当前内容，顺序为标题 → 参数 → 数据包（可为空）→ 结束帧。
// phase 表示当前动作，分别为准备发送、等待应答、等待缓冲区空出。
void BlueTestFastSendGroup(TestSet_t *set)
{
    if (set->fastSendState == FAST_SEND_IDLE || set->fastSendState == FAST_FAILED)
        return;

    // 初次启动或上一帧已确认时，发送新帧后立即返回，下次调用再检查应答。
    if (set->phase == FAST_READY)
    {
        fastSendCurrentFrame(set);
        return;
    }

    // 先取出并清除应答，再判断本地超时，避免刚收到的成功应答被超时覆盖。
    AckStatus_t ack = ackStatus;
    ackStatus = ACK_WAIT_RETURN;
    uint32_t now = HAL_GetTick();
    // 无符号减法计算本阶段经过的毫秒数，计时器从最大值回到 0 时也能正确计算短时间差。
    uint32_t elapsed = now - set->phaseStartMs;
    uint8_t finalFrame = (set->fastSendState == FAST_SEND_TRANSFER_END);

    // 结束帧必须等到 ACK_MP_DONE（小程序接收完成）。其他应答不会延长结束帧的等待时间。
    // 对于标题、参数和数据帧，当前逻辑也接受 ACK_OK、ACK_DUP 和 ACK_WAIT_MP。
    if (ack == ACK_MP_DONE || (!finalFrame &&
        (ack == ACK_OK || ack == ACK_DUP || ack == ACK_WAIT_MP)))
    {
        // 当前帧已确认，清零重试次数并准备下一帧。8 位帧号在 255 后回到 0。
        set->retryCount = 0;
        set->phase = FAST_READY;
        set->frameNumber++;
        switch (set->fastSendState)
        {
        case FAST_SEND_HEADER_STR:
            set->fastSendState = FAST_SEND_HEADER_PARAM;
            break;
        case FAST_SEND_HEADER_PARAM:
            // 空组没有数据包，参数确认后直接发结束帧。
            set->fastSendState = set->packetTotalSendCount ? FAST_SEND_DATA : FAST_SEND_TRANSFER_END;
            break;
        case FAST_SEND_DATA:
            // 只在确认后增加已发送包数。还有数据时保持 FAST_SEND_DATA，下一次按新索引取包。
            if (++set->packetSendCount >= set->packetTotalSendCount)
                set->fastSendState = FAST_SEND_TRANSFER_END;
            break;
        case FAST_SEND_TRANSFER_END:
            // 本组结束。外层根据 finish 决定切换到下一组，或显示传输完成。
            set->fastSendState = FAST_SEND_IDLE;
            set->frameNumber = 0;
            set->finish = 1;
            break;
        default:
            set->fastSendState = FAST_FAILED;
            break;
        }
        return;
    }

    // 已进入延时阶段时，沿用第一次收到 ACK_BUF_FULL 的时间，避免重复通知使等待不断延长。
    // 如果等待期间收到了有效的成功应答，上面的成功分支已提前返回。
    if (set->phase == FAST_RETRY_DELAY)
    {
        if (elapsed < FAST_BUF_RETRY_MS)
            return;
    }
    else if (ack == ACK_BUF_FULL)
    {
        // 收到缓冲区满的应答，从现在开始等待 200 ms，期间不阻塞主循环。
        set->phase = FAST_RETRY_DELAY;
        set->phaseStartMs = now;
        return;
    }
    else if (ack != ACK_MP_TIMEOUT && elapsed < FAST_ACK_TIMEOUT_MS)
    {
        // 未收到对端超时通知，本地等待也未满 5 秒，继续等待。
        return;
    }

    // 到这里说明延时已满、对端报告超时或本地等待超时。首次发送不计入重试次数。
    if (set->retryCount >= FAST_MAX_RETRIES)
    {
        set->fastSendState = FAST_FAILED;
        return;
    }
    // 保留原帧号和包索引，重发同一帧，并重新开始计时。
    set->retryCount++;
    fastSendCurrentFrame(set);
}

// 为 20 组实验数据建立发送配置。
void TS009TestSetAssignmentInit()
{
    for (uint8_t i = 0; i < 20; i++)
    {
        // 保存各组采样数组的地址，发送时直接从对应组读取数据。
        myFastTestSet[i].array0 = &test1CountArray[i];
        myFastTestSet[i].array1 = volumeGroupArray[i];
        myFastTestSet[i].array2 = tmptGroupArray[i];
        myFastTestSet[i].array3 = airPrsGroupArray[i];

        myFastTestSet[i].finalCount = &test1CountArray[i];
        myFastTestSet[i].packetSendCount = 0;
        myFastTestSet[i].packetTotalSendCount = 0;
        // 绑定四种帧的发送函数，供 fastSendCurrentFrame 调用。
        myFastTestSet[i].sendPacket = fastSendData;
        myFastTestSet[i].sendTitle = fastBlueSendTitle;
        myFastTestSet[i].sendHeaderParam = sendHeaderParam;
        myFastTestSet[i].sendTransferFinish = sendTransferFinish;
        myFastTestSet[i].finish = 1;
    }
}

// 每次启动传输时初始化选中的组。全部发送时，调用方会依次初始化 20 组。
void fastSendDataInit(TestSet_t *set)
{
    set->fastSendState = FAST_SEND_HEADER_STR;
    set->phase = FAST_READY;
    set->retryCount = 0;
    set->frameNumber = 0;
    ackStatus = ACK_WAIT_RETURN;
    set->finish = 0;
    set->packetSendCount = 0;
    // 数据行数除以每包行数，向上取整。例如每包 5 行，11 行需要 3 包。
    set->packetTotalSendCount = (set->finalCount[0] + PacketRowNumber - 1) / PacketRowNumber;
}

// 主循环中的蓝牙发送入口，仅在单组或全部组发送模式下工作。
void fastBlueSendData() // 蓝牙发送
{
    if (esp32State != ESP32_BLUE_SENDTEST1_STATE && esp32State != ESP32_BLUE_TEST1_SIMPLE_STATE)
        return;

    // transferGroup 是从 0 开始的组索引。单组和全部组共用同一个发送流程。
    TestSet_t *set = &myFastTestSet[transferGroup];
    BlueTestFastSendGroup(set);
    if (set->fastSendState == FAST_FAILED)
    {
        // 当前组失败时停止整个发送任务，恢复串口模式并弹出组选择界面，供用户重新选择。
        esp32State = ESP32_232_STATE;
        //SetSubScreen(BlueGroupChooseID);
        return;
    }
    if (!set->finish)
        return;

    // 全部发送时，索引 19 是最后一组。切换组后由下一轮主循环发送该组标题。
    if (esp32State == ESP32_BLUE_SENDTEST1_STATE && transferGroup < 19)
    {
        transferGroup++;
        return;
    }
    // 单组已完成，或全部 20 组均已完成。
    esp32State = ESP32_232_STATE;
    SetSubScreen(BluetoothTransferFinishID);
}
