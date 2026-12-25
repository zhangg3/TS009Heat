#include "esp32.h"
#include "string.h"
#include "screen.h"
#include "delay.h"
#include "hmi_driver.h"

ESP32QUEUE esp32_que = {0, 0, {0}}; // 指令队列
uint32_t esp32_cmd_state = 0;       // 队列帧尾检测状态
esp32_qsize esp32_cmd_pos = 0;      // 当前指令指针位置

esp32_qsize esp32_size = 0;
uint8_t esp32_cmd_buffer[ESP32_CMD_MAX_SIZE];

_Bool ble_state_flag = 0;  // 蓝牙标志位
_Bool wifi_state_flag = 0; // WIFI标志位

uint8_t wlan_ssid[60] = {0};                                                        // WIFI名称
uint8_t wlan_password[60] = {0};                                                    // WIFI密码
uint8_t wlan_service_IP[60] = {0};                                                  // WIFI服务器IP
uint8_t wlan_service_port[60] = {0};                                                // WIFI服务器端口
uint8_t ble_name[60] = {0};                                                         // 蓝牙名称
uint8_t ble_mac[20] = {0};                                                          // 蓝牙MAC地址
uint8_t ble_paring_code[7] = {0};                                                   // 蓝牙配对码
uint8_t rs232_baud_rate[7] = {0};                                                   // 波特率
uint8_t ble_msg_receive_ok[] = {0x6F, 0x6B, 0x0D, 0x0A, 0x12};                      // 蓝牙接收OK
uint8_t ble_msg_receive_error[] = {0x65, 0x72, 0x72, 0x6F, 0x72, 0x0D, 0x0A, 0x12}; // 蓝牙接收ERROR
uint8_t ble_msg_send_state = 0;                                                     // 接收到OK置为1，代表可以发送下一组数据，接收到ERROR置为2，代表再次发送本条数据
uint8_t ble_connect_state_esp32_return = 0;                                         // 0：蓝牙未打开 1：蓝牙未连接 2：蓝牙已连接
uint8_t esp32State = 0;                                                             // 0的时候232通讯，1的时候蓝牙通讯

AckStatus_t ackStatus = ACK_WAIT_RETURN; // 蓝牙快速传输应答
// 清空数据
void esp32_queue_reset(void)
{
    esp32_que.esp32_head = 0;
    esp32_que.esp32_tail = 0;
    esp32_cmd_pos = 0;
    esp32_cmd_state = 0;
}

// 添加指令数据
void esp32_queue_push(esp32_qdata esp32_data)
{
    esp32_qsize esp32_pos = (esp32_que.esp32_head + 1) % ESP32_QUEUE_MAX_SIZE;

    if (esp32_pos != esp32_que.esp32_tail)
    {
        esp32_que.esp32_data[esp32_que.esp32_head] = esp32_data;
        esp32_que.esp32_head = esp32_pos;
    }
}

void esp32_queue_pop(esp32_qdata *esp32_data)
{
    if (esp32_que.esp32_tail != esp32_que.esp32_head)
    {
        *esp32_data = esp32_que.esp32_data[esp32_que.esp32_tail];
        esp32_que.esp32_tail = (esp32_que.esp32_tail + 1) % ESP32_QUEUE_MAX_SIZE;
        // delay_us(5);//中断过多可能丢来不急
    }
}

// 获取队列中有效数据个数
esp32_qsize esp32_queue_size()
{
    return ((esp32_que.esp32_head + ESP32_QUEUE_MAX_SIZE - esp32_que.esp32_tail) % ESP32_QUEUE_MAX_SIZE);
}

// 获取当前系统时间
uint32_t get_current_time_ms(void)
{
    //    return system_time;
    __NOP();
    return 0;
}

esp32_qsize esp32_queue_find_cmd(esp32_qdata *buffer, esp32_qsize buf_len)
{
    static uint32_t last_data_time = 0;
    esp32_qsize esp32_cmd_size = 0;
    esp32_qdata esp32_data = 0;

    // 获取当前时间
    uint32_t current_time = get_current_time_ms();

    if ((esp32_cmd_pos > 0) && ((current_time - last_data_time) > 2)) // 超过两毫秒间隔就代表一整条指令接收完成
    {
        // 超时，返回当前已经接收到的指令长度
        esp32_cmd_size = esp32_cmd_pos;
        esp32_cmd_pos = 0;
        return esp32_cmd_size;
    }

    while (esp32_queue_size() > 0)
    {
        // 取一个数据
        esp32_queue_pop(&esp32_data);
        last_data_time = current_time; // 更新最后接收时间

        // 放置缓冲区溢出
        if (esp32_cmd_pos >= buf_len)
        {
            esp32_cmd_size = esp32_cmd_pos;
            esp32_cmd_pos = 0;
            return esp32_cmd_size;
        }

        // 存入数据
        buffer[esp32_cmd_pos++] = esp32_data;
    }

    return 0;
}

// 和校验
uint8_t sum_low_8bits(uint8_t *number, uint16_t count)
{
    uint32_t total = 0;
    uint16_t i = 0;

    for (i = 0; i < count; i++)
    {
        total += number[i];
    }

    return (uint8_t)(total & 0xFF);
}

esp32_qsize esp32_queue_find_cmd1(esp32_qdata *buffer, esp32_qsize buf_len)
{
    esp32_qsize esp32_cmd_size = 0;
    esp32_qdata esp32_data = 0;
    static uint16_t dataAllLength, n;
    uint8_t sum_low;
    // 获取当前时间
    // uint32_t current_time = get_current_time_ms();

    while (esp32_queue_size() > 0)
    {
        // 取一个数据
        esp32_queue_pop(&esp32_data);

        if (esp32_data != 0xEE && esp32_cmd_pos == 0)
        {
            continue;
        }
        if (esp32_data != 0xBE && esp32_cmd_pos == 1)
        {
            esp32_cmd_pos = 0;
        }
        if (esp32_cmd_pos == 3)
        {
            n = esp32_data;
            dataAllLength = n + 6; // 数据长度n+帧头2+功能码1+数字长度+校验码+连接码
        }

        // 放置缓冲区溢出
        if (esp32_cmd_pos < buf_len)
        {
            buffer[esp32_cmd_pos++] = esp32_data;
        }

        // 存入数据
        // buffer[esp32_cmd_pos++] = esp32_data;
        if (esp32_cmd_pos == dataAllLength)
        {
            esp32_cmd_size = esp32_cmd_pos;
            esp32_cmd_pos = 0;
            sum_low = sum_low_8bits(buffer, n + 4);
            if (sum_low != buffer[n + 4])
            {
                esp32_cmd_pos = 0;
                return 0;
            }
            return esp32_cmd_size;
        }
    }
    //		esp32_cmd_pos=0;
    return 0;
}
uint8_t temp_data[200] = {0};

void stm32_to_esp32_data(cmd_code_t cmd_code, uint8_t *p, uint16_t len, link_code_t link_code)
{
    temp_data[0] = 0xEE;
    temp_data[1] = 0xBE;
    temp_data[2] = cmd_code;
    temp_data[3] = len;
    memcpy((uint8_t *)&temp_data[4], p, len);
    temp_data[len + 4] = sum_low_8bits(temp_data, len + 4);
    temp_data[len + 5] = link_code;
    HAL_UART_Transmit(&huart2, temp_data, len + 6, 100);
}

/*
    总长度 n
    data[0]+data[1] 帧头
    data[2] 功能码
    data[3]	数据长度 (data[4]~data[n-3]的长度)
    data[4]_data[n-3]	数据
    data[n-2]	校验和
    data[n-1]	连接码
*/
void esp32_to_stm32_data_process(uint8_t *data, uint16_t data_len)
{

    if (data[data_len - 1] == 0x10) // 模块通讯连接码
    {
        if ((data[0] == 0xEE) && (data[1] == 0xBE)) // 校验帧头
        {
            switch (data[2])
            {
            case rs232_baud_rate_set:
                memset(rs232_baud_rate, 0, sizeof(rs232_baud_rate));
                memcpy(rs232_baud_rate, &data[4], data[3]);
                break;

            case wifi_ssid_set:
                memset(wlan_ssid, 0, sizeof(wlan_ssid));
                memcpy(wlan_ssid, &data[4], data[3]);
                break;

            case wifi_password_set:
                memset(wlan_password, 0, sizeof(wlan_password));
                memcpy(wlan_password, &data[4], data[3]);
                break;

            case wifi_service_IP_set:
                memset(wlan_service_IP, 0, sizeof(wlan_service_IP));
                memcpy(wlan_service_IP, &data[4], data[3]);
                break;

            case wifi_service_port_set:
                memset(wlan_service_port, 0, sizeof(wlan_service_port));
                memcpy(wlan_service_port, &data[4], data[3]);
                break;

            case wifi_state:
                wifi_state_flag = 1;
                break;

            case ble_name_set:
                memset(ble_name, 0, sizeof(ble_name));
                memcpy(ble_name, &data[4], data[3]);
                SetTextValue(BluetoothConfigID, 3, ble_name); // 显示蓝牙名称
                break;

            case ble_mac_set:
                memset(ble_mac, 0, sizeof(ble_mac));
                memcpy(ble_mac, &data[4], data[3]);
                SetTextValue(BluetoothConfigID, 4, ble_mac); // 显示蓝牙mac地址
                break;

            case ble_paring:
                memset(ble_paring_code, 0, sizeof(ble_paring_code));
                memcpy(ble_paring_code, &data[4], data[3]);
                SetTextValue(BluetoothConfigID, 5, ble_paring_code); // 显示蓝牙配对码
                break;

            case ble_state:
                ble_state_flag = 1;
                break;

            case ble_connect_state:
                ble_connect_state_esp32_return = data[4]; // 传递蓝牙状态标志位
                break;

            default:
                break;
            }
        }
    }
    else if (data[data_len - 1] == 0x12) // 外部蓝牙传输到stm32数据
    {
        if ((data[0] == 0xEE) && (data[1] == 0xBE)) // 校验帧头
        {
            if (data[2] == 0x5F)
            {
                ackStatus = data[5];
            }
        }
        // if (memcmp(data, ble_msg_receive_ok, data_len) == 0) // 接收到的数据为OK
        // {
        //     ble_msg_send_state = 1;
        // }
        // else if (memcmp(data, ble_msg_receive_error, data_len) == 0) // 接收到的数据为ERROR
        // {
        //     ble_msg_send_state = 2;
        // }
    }
    else if (data[data_len - 1] == 0x11) // rs232数据
    {
    }
    else if (data[data_len - 1] == 0x15) // rs232数据
    {
        //process_232_data(data, data_len);
    }
}

void esp32_to_stm32_data_check(void)
{

    esp32_size = esp32_queue_find_cmd1(esp32_cmd_buffer, ESP32_CMD_MAX_SIZE);
    if (esp32_size)
    {
        esp32_to_stm32_data_process(esp32_cmd_buffer, esp32_size);
    }
}
