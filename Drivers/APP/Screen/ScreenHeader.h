/*
 * ScreenHeader.h
 *
 *  Created on: Mar 19, 2026
 *      Author: 11481
 */

#ifndef APP_SCREEN_SCREENHEADER_H_
#define APP_SCREEN_SCREENHEADER_H_
#include <stdio.h>
#include "string.h"
#include "UpdateUI.h"
#include "screen.h"
#include "myCommand.h"
#include "can.h"
#include "esp32.h"
#include "delay.h"
#include "calibration.h"

#define FanON HAL_GPIO_WritePin(FENGSHAN_EN_GPIO_Port,FENGSHAN_EN_Pin,GPIO_PIN_SET)
#define FanOFF HAL_GPIO_WritePin(FENGSHAN_EN_GPIO_Port,FENGSHAN_EN_Pin,GPIO_PIN_RESET)

enum Test1Type
{
    Isothermal = 0, // 等温实验 0
    Isochoric,      // 等容实验 1
    Isobaric        // 等压实验 2
};
enum ScreenIDType
{
    MainTestID,                // 0  实验界面
    CollcetPopup_ScreenID,     //采集弹窗
    BluetoothConfigID,         // 1  蓝牙配置界面
    BluetoothTransferringID,   // 2  蓝牙传输中弹窗
    BluetoothTransferFinishID, // 3  蓝牙传输完成弹窗
    BluetoothNotOpenID,        // 4  蓝牙未打开弹窗
    BackendSettingsID,         // 5  后台设置界面
    ParamCalibrID,             // 6  传感器校准界面
    BluetoothIntroductionID,   // 7  蓝牙介绍界面
    PIDSettingID,              // 8  PID设置界面
    SavePopupID,               // 9 保存弹窗
    DataCurveID,               // 10 表格曲线界面
    StartupID,                 // 11 启动界面
    BlueSendChooseID ,     // 12 蓝牙发送选择界面
};
extern uint16 currentScreen, lastScreen;
extern float test1Location[200], test1Tmpt[200], test1AirPrs[200];
extern float test1LctArray[3][200], test1TmptArray[3][200], test1AirPrsArray[3][200]; // 0:等温实验，1:等容实验，2:等压实验
extern uint8_t state_array[2];
extern uint8_t PT100HeatBtnState, PT100CoolBtnState,FanBtnState;

#endif /* APP_SCREEN_SCREENHEADER_H_ */
