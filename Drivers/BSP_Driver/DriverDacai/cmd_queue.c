#include "cmd_queue.h"
#include <stdint.h>
#include "hmi_driver.h"
#define CMD_HEAD 0XEE // 命令帧头定义（单字节）
#define CMD_TAIL 0XFFFCFFFF // 命令帧尾定义（4字节，注意字节序，这里使用32位整数直接比较）

// 环形队列结构体，用于存储接收到的数据
typedef struct _QUEUE
{
    qsize _head;               // 队列头索引，指向下一个要写入的位置
    qsize _tail;               // 队列尾索引，指向下一个要读取的位置
    qdata _data[QUEUE_MAX_SIZE]; // 数据缓冲区，大小由QUEUE_MAX_SIZE决定
} QUEUE;


static QUEUE que ;// 静态队列实例，初始化为空
static uint32_t cmd_state = 0;// 静态变量，用于累积最近4个字节以匹配帧尾
static qsize cmd_pos = 0;// 静态变量，记录当前正在组装的数据帧在用户缓冲区中的位置

// 重置队列和状态机
void queue_reset()
{
    que._head = que._tail = 0;   // 清空队列
    cmd_pos = cmd_state = 0;     // 重置帧组装状态
}

// 向队列中压入一个字节数据
void queue_push(qdata _data)
{
    // 计算新的头索引（环形缓冲）
    qsize pos = (que._head + 1) % QUEUE_MAX_SIZE;
    // 检查队列是否已满（头+1等于尾表示满）
    if (pos != que._tail)
    {
        que._data[que._head] = _data; // 存入数据
        que._head = pos;               // 移动头指针
    }
    // 如果队列满，则丢弃该数据（静默丢失）
}

// 从队列中弹出一个字节数据（静态函数，内部使用）
static void queue_pop(qdata* _data)
{
    // 检查队列是否非空（头不等于尾）
    if (que._tail != que._head)
    {
        *_data = que._data[que._tail];       // 取出数据
        que._tail = (que._tail + 1) % QUEUE_MAX_SIZE; // 移动尾指针
    }
}

// 获取队列中当前有效数据的字节数
static qsize queue_size()
{
    // 环形队列长度计算公式
    return ((que._head + QUEUE_MAX_SIZE - que._tail) % QUEUE_MAX_SIZE);
}


qsize queue_find_cmd(qdata *buffer, qsize buf_len)
{
    qsize cmd_size = 0;      // 找到的帧长度
    qdata _data = 0;

    while (queue_size() > 0) // 当队列非空时循环
    {
        // 从队列中取出一个字节
        queue_pop(&_data);

        // 如果当前是帧的第一个字节（cmd_pos==0），且该字节不是帧头，则丢弃并继续
        if (cmd_pos == 0 && _data != CMD_HEAD)
        {
            continue; // 不同步，跳过该字节
        }

        // 将当前字节存入用户缓冲区（防止溢出）
        if (cmd_pos < buf_len)
            buffer[cmd_pos++] = _data;

        // 更新状态机：将新字节移入低8位，形成最近4字节的累积值
        cmd_state = ((cmd_state << 8) | _data);

        // 检查最近4字节是否匹配帧尾
        if (cmd_state == CMD_TAIL)
        {
            cmd_size = cmd_pos;          // 记录当前帧的总字节数（包括帧头、数据、帧尾）
            cmd_state = 0;                // 重置帧尾检测状态
            cmd_pos = 0;                  // 重置帧内位置指针

#if (CRC16_ENABLE)

            if (!CheckCRC16(buffer + 1, cmd_size - 5))
                return 0;                 // CRC校验失败，返回0（丢弃此帧）

            cmd_size -= 2;                 // 成功则去掉CRC两个字节，返回实际数据长度（不含CRC）
#endif
            return cmd_size;               // 返回有效帧长度
        }
    }
    // 队列已空，未找到完整帧
    return 0;
}
