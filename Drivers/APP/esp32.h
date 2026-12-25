#ifndef __ESP32_H
#define __ESP32_H

#include "stdint.h"
#define ESP32_CMD_HEAD 0xEE      // 帧头
#define ESP32_CMD_TAIL 0xFFEFFC  // 帧尾
#define ESP32_QUEUE_MAX_SIZE 256 // 接收缓冲区大小
#define ESP32_CMD_MAX_SIZE 256

#define ESP32_232_STATE 0
#define ESP32_BLUE_STATE 1
#define ESP32_BLUE_SENDTEST1_STATE 2
#define ESP32_BLUE_TEST1_SIMPLE_STATE 3
#define ESP32_BLUE_SENDTEST2_STATE 4
#define ESP32_BLUE_TEST2_SIMPLE_STATE 5

typedef unsigned char esp32_qdata;
typedef unsigned short esp32_qsize;

typedef enum
{
    ACK_OK = 0x01,          // 成功收到
    ACK_DUP = 0x00,         // 重复帧，已丢弃
    ACK_BUF_FULL = 0x02,    // 缓冲区满，延时200ms重发
    ACK_MP_TIMEOUT = 0x03,  // 小程序端超时 → 判定失败
    ACK_WAIT_MP = 0x04,     // 已收到，等待小程序完成
    ACK_MP_DONE = 0xFF,     // 小程序端成功完成接收
    ACK_WAIT_RETURN = 0xDD, // 等待返回
} AckStatus_t;

typedef enum
{
    esp32_stm32 = 0x10,
    esp32_rs232,
    esp32_ble,
    esp32_wifi,
    esp32_pc = 0x20,
} link_code_t;

typedef enum
{
    wifi_state = 0xEF,
    wifi_protocol = 0xEE,
    wifi_ssid_set = 0xED,
    wifi_password_set = 0xEC,
    wifi_service_IP_set = 0xEB,
    wifi_service_port_set = 0xEA,

    ble_state = 0xDF,
    ble_name_set = 0xDD,
    ble_data_write = 0xDC,
    ble_mac_set = 0xDB,
    ble_paring = 0xDA,
    ble_connect_state = 0xD0,

    rs232_baud_rate_set = 0xCD,
    rs232_check_bit = 0xCC,

    MiniProgramMsgSend = 0x11

} cmd_code_t;

typedef struct ESP32_QUEUE
{
    esp32_qsize esp32_head;                       // 队列头
    esp32_qsize esp32_tail;                       // 队列尾
    esp32_qsize esp32_data[ESP32_QUEUE_MAX_SIZE]; // 队列数据缓冲区
} ESP32QUEUE;

extern AckStatus_t ackStatus;
extern ESP32QUEUE esp32_que;
extern esp32_qsize esp32_cmd_pos; // 当前指令指针位置
extern _Bool ble_state_flag;
extern _Bool wifi_state_flag;
extern uint8_t wlan_ssid[60];         // WIFI名称
extern uint8_t wlan_password[60];     // WIFI密码
extern uint8_t wlan_service_IP[60];   // WIFI服务器IP
extern uint8_t wlan_service_port[60]; // WIFI服务器端口
extern uint8_t ble_name[60];          // 蓝牙名称
extern uint8_t ble_mac[20];           // 蓝牙MAC地址
extern uint8_t rs232_baud_rate[7];    // 波特率
extern uint8_t ble_paring_code[7];    // 蓝牙配对码
extern uint8_t ble_msg_send_state;
extern uint8_t ble_connect_state_esp32_return;
extern uint8_t esp32State; // 0的时候232通讯，1的时候蓝牙通讯
extern uint8_t esp32_cmd_buffer[ESP32_CMD_MAX_SIZE];
void stm32_to_esp32_data(cmd_code_t cmd_code, uint8_t *p, uint16_t len, link_code_t link_code);
void esp32_to_stm32_data(void);
// void esp32_ack_data(uint8_t *p,uint16_t len);
void esp32_queue_push(esp32_qdata esp32_data);
void esp32_queue_reset(void);
void esp32_to_stm32_data_check(void);
#endif
