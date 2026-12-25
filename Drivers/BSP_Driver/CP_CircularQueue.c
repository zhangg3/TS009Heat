
#include "CP_CircularQueue.h"
#include "main.h"
#include "ScreenHeader.h"
#include "TS009_Exeperiment.h"

uint8_t deviceNumber[30] = "000001";
uint8_t deviceModel[50] = "TS009";
uint8_t g_rx_byte;
static uart_ring_t g_uart_rx;

/* 8 位累加和，对 buf[0] ~ buf[len-1] 求和，取低 8 位 */
static uint8_t sum_low_8bits(const uint8_t *buf, uint16_t len)
{
    uint8_t sum = 0;
    uint16_t i;

    for (i = 0; i < len; i++)
    {
        sum += buf[i];
    }
    return sum;
}

/* 中断里调用：入队一个字节 */
static inline void uart_ring_push(uart_ring_t *r, uint8_t data)
{
    uint16_t next = (uint16_t)((r->head + 1U) & (UART_RX_BUF_SIZE - 1U));

    if (next != r->tail) /* 未满 */
    {
        r->buf[r->head] = data;
        r->head = next;
    }
    /* 满了就丢弃，避免覆盖未处理数据 */
}

/* 主循环调用：是否有数据 */
static inline uint16_t uart_ring_available(const uart_ring_t *r)
{
    return (uint16_t)((r->head - r->tail) & (UART_RX_BUF_SIZE - 1U));
}

/* 主循环调用：出队一个字节 */
static inline uint8_t uart_ring_pop(uart_ring_t *r, uint8_t *data)
{
    if (r->head == r->tail)
    {
        return 0; /* 空 */
    }
    *data = r->buf[r->tail];
    r->tail = (uint16_t)((r->tail + 1U) & (UART_RX_BUF_SIZE - 1U));
    return 1;
}

void My_UART_RxCpltCallback(UART_HandleTypeDef *huart)
{
    if (huart->Instance == USART1)
    {
        uart_ring_push(&g_uart_rx, g_rx_byte);
        HAL_UART_Receive_IT(&huart1, &g_rx_byte, 1);
    }
}

/* 初始化时启动接收 */
void uart1_rx_start(void)
{
    HAL_UART_Receive_IT(&huart1, &g_rx_byte, 1);
}

/*
 * 协议帧格式：
 *   EE BE | Function(2字节) | LEN(1字节) | Payload(LEN字节) | Checksum(1字节)
 *
 * 帧内索引：
 *   [0]     0xEE
 *   [1]     0xBE
 *   [2]     Function 高字节
 *   [3]     Function 低字节
 *   [4]     LEN
 *   [5..]   Payload
 *   [5+LEN] Checksum
 *   总长 = LEN + 6
 *
 * 返回值：>0 表示收到一帧完整合法数据，返回值为整帧长度；0 表示暂无完整帧。
 */
uint16_t CP_queue_find_cmd(uint8_t *buffer, uint16_t buf_len)
{
    uint8_t data;
    static uint16_t s_pos = 0;       /* 当前帧已收字节数 */
    static uint16_t s_frame_len = 0; /* 当前帧总长度，收满 LEN 后确定 */
    uint8_t checksum;
    uint16_t ret_len;

    if (buffer == NULL || buf_len < 6U)
    {
        return 0;
    }

    while (uart_ring_pop(&g_uart_rx, &data))
    {
        /* ---- 状态0：等待帧头 0xEE ---- */
        if (s_pos == 0U)
        {
            if (data == 0xEEU)
            {
                buffer[0] = data;
                s_pos = 1U;
            }
            continue;
        }

        /* ---- 状态1：等待帧头 0xBE ---- */
        if (s_pos == 1U)
        {
            if (data == 0xBEU)
            {
                buffer[1] = data;
                s_pos = 2U;
            }
            else
            {
                s_pos = 0U;
                s_frame_len = 0U;

                /* 处理 EE EE BE：第一个 EE 作为新帧头 */
                if (data == 0xEEU)
                {
                    buffer[0] = data;
                    s_pos = 1U;
                }
            }
            continue;
        }

        /* ---- 状态2~5：接收 Function(2) + LEN(1) ---- */
        /* 缓冲区防溢出 */
        if (s_pos >= buf_len)
        {
            s_pos = 0U;
            s_frame_len = 0U;
            continue;
        }

        buffer[s_pos++] = data;

        /* 刚收完 LEN（s_pos == 5），计算整帧长度 */
        if (s_pos == 5U)
        {
            s_frame_len = (uint16_t)buffer[4] + 6U; /* LEN + 6 */

            if (s_frame_len > buf_len)
            {
                /* 帧长超过缓冲区，丢弃整帧 */
                s_pos = 0U;
                s_frame_len = 0U;
                continue;
            }
        }

        /* ---- 收完整帧，校验 ---- */
        if ((s_frame_len != 0U) && (s_pos == s_frame_len))
        {
            ret_len = s_frame_len;
            checksum = sum_low_8bits(buffer, (uint16_t)(s_frame_len - 1U));

            s_pos = 0U;
            s_frame_len = 0U;

            if (checksum == buffer[ret_len - 1U])
            {
                return ret_len; /* 校验通过，返回整帧长度 */
            }
            /* 校验失败：丢弃，继续找下一帧 */
            continue;
        }
    }

    return 0; /* 环形缓冲区暂时没有数据 */
}
void CP_esp32_to_stm32_data_check(void)
{
    uint8_t frame[256];
    uint16_t frame_len = CP_queue_find_cmd(frame, 256);
    if (frame_len)
    {
        CP_to_stm32_data_process(frame, frame_len);
    }
}

void CP_to_esp32_data(uint16_t cmd_code, uint8_t *p, uint8_t len)
{
    uint8_t temp_data[200] = {0};
    temp_data[0] = 0xEE;
    temp_data[1] = 0xBE;
    temp_data[2] = cmd_code >> 8;
    temp_data[3] = cmd_code & 0xff;
    temp_data[4] = len;
    memcpy((uint8_t *)&temp_data[5], p, len);
    temp_data[len + 5] = sum_low_8bits(temp_data, len + 5);
    HAL_UART_Transmit(&huart1, temp_data, len + 6, 100);
}

void CP_to_stm32_data_process(uint8_t *data, uint16_t data_len)
{
    uint16_t function;
    uint8_t payload_len;
    uint8_t *payload;
    uint8_t sendData[200];
    uint8_t sendCount = 0;
    uint16_t cmd_code;
    /* 解析字段 */
    function = ((uint16_t)data[2] << 8) | data[3];
    payload_len = data[4];
    payload = &data[5];
    switch (function)
    {
        /*发送设备消息*/
    case 0x0000:
        char utf8_Name[] = "气体状态方程实验仪";
        char guJianBanBen[] = "V1.1";
        cmd_code = 0x0000;

        memcpy(&sendData[sendCount], deviceNumber, strlen((const char *)deviceNumber)); // 设备编号电压表
        sendCount += strlen((const char *)deviceNumber);
        sendData[sendCount++] = 0x0D; // 分隔符
        sendData[sendCount++] = 0x0A; // 分隔符

        memcpy(&sendData[sendCount], deviceModel, strlen((const char *)deviceModel)); // 设备型号
        sendCount += strlen((const char *)deviceModel);
        sendData[sendCount++] = 0x0D; // 分隔符
        sendData[sendCount++] = 0x0A; // 分隔符

        memcpy(&sendData[sendCount], utf8_Name, strlen((const char *)utf8_Name)); // 设备型号
        sendCount += strlen((const char *)utf8_Name);
        sendData[sendCount++] = 0x0D; // 分隔符
        sendData[sendCount++] = 0x0A; // 分隔符

        memcpy(&sendData[sendCount], guJianBanBen, strlen((const char *)guJianBanBen)); // 设备型号
        sendCount += strlen((const char *)guJianBanBen);
        CP_to_esp32_data(cmd_code, sendData, sendCount);
        break;

        /*发送全部消息*/
    case 0x0200:
        cmd_code = 0x0200;
        // if (CanLctReturnTime >= 3 || CanPrsReturnTime >= 3 || CanLctReturnTime >= 3)
        // {
        //     sendData[sendCount++] = 0x00; //
        //     sendData[sendCount++] = 0x04; //传感器未全部连接
        //     CP_to_esp32_data(cmd_code, sendData, sendCount);
        // }

        sendData[sendCount++] = 0x0;                          // 剩余帧数
        memcpy(&sendData[sendCount], &airPrs, sizeof(float)); // 气压值
        sendCount += sizeof(float);
        memcpy(&sendData[sendCount], &displacement, sizeof(float)); // 位移值
        sendCount += sizeof(float);
        memcpy(&sendData[sendCount], &remainVolume, sizeof(float)); // 剩余体积
        sendCount += sizeof(float);
        memcpy(&sendData[sendCount], &tmpt, sizeof(float)); // 温度
        sendCount += sizeof(float);
        memcpy(&sendData[sendCount], &filmTmpt, sizeof(float)); // 加热膜温度
        sendCount += sizeof(float);
        memcpy(&sendData[sendCount], &PT100SetTmpt, sizeof(float)); // 设定加热温度
        sendCount += sizeof(float);
        sendData[sendCount++] = PT100HeatBtnState; // 加热状态
        sendData[sendCount++] = FanBtnState;       // 风扇状态
        CP_to_esp32_data(cmd_code, sendData, sendCount);
        break;

    default:
        break;
    }
}
