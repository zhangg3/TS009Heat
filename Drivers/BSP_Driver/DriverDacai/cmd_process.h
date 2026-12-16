#ifndef _CMD_PROCESS_H
#define _CMD_PROCESS_H
#include "hmi_driver.h"


#define NOTIFY_TOUCH_PRESS         0X01  // 触摸按下通知
#define NOTIFY_TOUCH_RELEASE       0X03  // 触摸松开通知
#define NOTIFY_WRITE_FLASH_OK      0X0C  // 写FLASH成功
#define NOTIFY_WRITE_FLASH_FAILD   0X0D  // 写FLASH失败
#define NOTIFY_READ_FLASH_OK       0X0B  // 读FLASH成功
#define NOTIFY_READ_FLASH_FAILD    0X0F  // 读FLASH失败
#define NOTIFY_MENU                0X14  // 菜单事件通知
#define NOTIFY_TIMER               0X43  // 定时器定时通知
#define NOTIFY_CONTROL             0XB1  // 控件更新通知
#define NOTIFY_READ_RTC            0XF7  // 读取RTC时间
#define MSG_GET_CURRENT_SCREEN     0X01  // 画面ID变化通知
#define MSG_GET_DATA               0X11  // 控件数据通知

#define PTR2U16(PTR) ((((uint8 *)(PTR))[0]<<8)|((uint8 *)(PTR))[1])  // 从缓冲区提取16位数据
#define PTR2U32(PTR) ((((uint8 *)(PTR))[0]<<24)|(((uint8 *)(PTR))[1]<<16)|(((uint8 *)(PTR))[2]<<8)|((uint8 *)(PTR))[3])  // 从缓冲区提取32位数据


enum CtrlType
{
    kCtrlUnknown=0x0,
    kCtrlButton=0x10,                     // 按钮
    kCtrlText,                            // 文本
    kCtrlProgress,                        // 进度条
    kCtrlSlider,                          // 滑块
    kCtrlMeter,                            // 仪表
    kCtrlDropList,                        // 下拉列表
    kCtrlAnimation,                       // 动画
    kCtrlRTC,                             // 时间显示
    kCtrlGraph,                           // 曲线图控件
    kCtrlTable,                           // 表格控件
    kCtrlMenu,                            // 菜单控件
    kCtrlSelector,                        // 选择控件
    kCtrlQRCode,                          // 二维码
};

#pragma pack(push)
#pragma pack(1)                           // 按字节对齐

typedef struct
{
    uint8    cmd_head;                    // 帧头

    uint8    cmd_type;                    // 命令类型(UPDATE_CONTROL)
    uint8    ctrl_msg;                    // CtrlMsgType-指示消息类型
    uint16   screen_id;                   // 消息所在的画面ID
    uint16   control_id;                  // 消息所在的控件ID
    uint8    control_type;                // 控件类型

    uint8    param[256];                  // 可变长度参数，最大256字节

    uint8  cmd_tail[4];                   // 帧尾
}CTRL_MSG,*PCTRL_MSG;


typedef struct
{
    uint8    cmd_head;                    // 帧头

    uint8    cmd_type;                    // 命令类型(UPDATE_CONTROL)
    uint8    ctrl_msg;                    // CtrlMsgType-指示消息类型
    uint8    length;                      // 数据长度
   
    uint8    param[256];                  // 可变长度参数，最大256字节

    uint8    cmd_tail[2];                   // 帧尾
}CTRL_MSG_232,*PCTRL_MSG_232;

#pragma pack(pop)
/*! 
*  \brief  消息处理函数
*  \param msg 待处理消息
*  \param size 消息长度
*/
void ProcessMessage( PCTRL_MSG msg, uint16 size );
void ProcessMessage_232( PCTRL_MSG_232 msg, uint16 size );
/*! 
*  \brief  画面切换通知
*  \details  当前画面改变时(收到GetScreen)执行此函数
*  \param screen_id 当前画面ID
*/
void NotifyScreen(uint16 screen_id);
/*! 
*  \brief  触摸屏事件响应
*  \param press 1按下事件，3松开事件
*  \param x x坐标
*  \param y y坐标
*/
void NotifyTouchXY(uint8 press,uint16 x,uint16 y);

/*! 
*  \brief  按钮控件通知
*  \details  当按钮状态改变(收到GetControlValue)时执行此函数
*  \param screen_id 画面ID
*  \param control_id 控件ID
*  \param state 按钮状态：0松开，1按下
*/
void NotifyButton(uint16 screen_id, uint16 control_id, uint8 state);
/*! 
*  \brief  文本控件通知
*  \details  当文本通过键盘改变(收到GetControlValue)时执行此函数
*  \details  文本控件内容以字符串形式下发到MCU，注意文本控件可能是数值输入
*  \details  需要在此函数中将下发的字符串转换成数值
*  \param screen_id 画面ID
*  \param control_id 控件ID
*  \param str 文本控件内容
*/
void NotifyText(uint16 screen_id, uint16 control_id, uint8 *str);
/*!                                                                              
*  \brief  进度条控件通知
*  \details  收到GetControlValue时执行此函数
*  \param screen_id 画面ID
*  \param control_id 控件ID
*  \param value 值
*/   
void NotifyProgress(uint16 screen_id, uint16 control_id, uint32 value);
/*!                                                                              
*  \brief  滑块控件通知
*  \details  当滑块位置改变(收到GetControlValue)时执行此函数
*  \param screen_id 画面ID
*  \param control_id 控件ID
*  \param value 值
*/    
void NotifySlider(uint16 screen_id, uint16 control_id, uint32 value);
/*! 
*  \brief  仪表控件通知
*  \details  收到GetControlValue时执行此函数
*  \param screen_id 画面ID
*  \param control_id 控件ID
*  \param value 值
*/
void NotifyMeter(uint16 screen_id, uint16 control_id, uint32 value);
/*! 
*  \brief  菜单控件通知
*  \details  当菜单项按下或松开时执行此函数
*  \param screen_id 画面ID
*  \param control_id 控件ID
*  \param item 菜单项索引
*  \param state 按钮状态：0松开，1按下
*/
void NotifyMenu(uint16 screen_id, uint16 control_id, uint8  item, uint8  state);

/*! 
*  \brief  选择控件通知
*  \details  当选型控件变化时执行此函数
*  \param screen_id 画面ID
*  \param control_id 控件ID
*  \param item 当前选项
*/
void NotifySelector(uint16 screen_id, uint16 control_id, uint8  item);
/*! 
*  \brief  定时器定时通知函数
*  \param screen_id 画面ID
*  \param control_id 控件ID
*/
void NotifyTimer(uint16 screen_id, uint16 control_id);
/*! 
*  \brief  读取用户FLASH状态应答
*  \param status 0失败，1成功
*  \param _data 读取的数据
*  \param length 数据长度
*/
void NotifyReadFlash(uint8 status,uint8 *_data,uint16 length);

/*! 
*  \brief  写用户FLASH状态应答
*  \param status 0失败，1成功
*/
void NotifyWriteFlash(uint8 status);
/*! 
*  \brief  读取RTC时间，注意返回的是BCD码
*  \param year 年（BCD码）
*  \param month 月（BCD码）
*  \param week 星期（BCD码）
*  \param day 日（BCD码）
*  \param hour 时（BCD码）
*  \param minute 分（BCD码）
*  \param second 秒（BCD码）
*/
void NotifyReadRTC(uint8 year,uint8 month,uint8 week,uint8 day,uint8 hour,uint8 minute,uint8 second);

#endif
