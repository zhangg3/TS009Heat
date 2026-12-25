#include "Screen.h"
#include "UpdateUI.h"
#include "hmi_driver.h"
#include "ScreenHeader.h"
#include "esp32.h"
#include "blueSendData.h"
#include "string.h"
#include "myCommand.h"
#include "TS009_Exeperiment.h"

// float test1Location[200], test1Tmpt[200], test1AirPrs[200];
// float test1LctArray[3][200], test1TmptArray[3][200], test1AirPrsArray[3][200]; // 0:等温实验，1:等容实验，2:等压实验
// int16_t volumeGroupArray[20][100],tmptGroupArray[20][100],airPrsGroupArray[20][100];//保存数组
// uint8_t PT100HeatBtnState = 0, PT100CoolBtnState = 0;
// uint8_t FanBtnState=0;
uint8_t state_array[2] = {0, 1};


void NotifyButton(uint16 screen_id, uint16 control_id, uint8 state)
{
  TS009_ExeperimentNotifyButton(screen_id, control_id, state);
  if (screen_id == BluetoothConfigID) // 蓝牙设置界面
  {
    if (control_id == 1 && state == 1) // 跳转回之前界面
    {
      esp32State = ESP32_232_STATE;
      SetScreen(lastScreen);
    }
    else if (control_id == 2) // 开关蓝牙
    {
      if (state)
      {
        stm32_to_esp32_data(ble_state, &state_array[1], 1, esp32_stm32);
      }
      else
      {
        stm32_to_esp32_data(ble_state, &state_array[0], 1, esp32_stm32);
      }
      AnimationPlayFrame(DataCurveID, 8, state);
    }
  }
  else if (screen_id == BluetoothTransferringID) // 蓝牙传输中弹窗
  {
    if (control_id == 2 && state == 1) // 跳转回之前界面
    {
      esp32State = ESP32_232_STATE;
      SetScreen(lastScreen);
    }
  }
  else if (screen_id == BluetoothTransferFinishID) // 蓝牙发送完成弹窗
  {
    if (control_id == 2 && state == 1) // 跳转回之前界面
    {
      SetScreen(lastScreen);
    }
  }
  else if (screen_id == BluetoothNotOpenID) // 蓝牙未打开弹窗
  {
    if (control_id == 2 && state == 1) // 跳转回之前界面
    {
      esp32State = ESP32_232_STATE;
      SetScreen(lastScreen);
    }
    else if (control_id == 3 && state == 1) // 跳转回之前界面
    {
      esp32State = ESP32_BLUE_STATE;
      SetScreen(BluetoothConfigID);
    }
  }
  else if (screen_id == ParamCalibrID) // 传感器校准
  {
    if (control_id == 15 && state == 1) // 校准
    {
      SendSetLctZeroCommand();
    }
    else if (control_id == 19 && state == 1) // 校准
    {
      CalibrationPara(&xAirPrs);
      SendAirPrsCoeff();
      SendAirPrsZero();
    }
    else if (control_id == 20 && state == 1) // 保存
    {
      SendAirPrsWriteFlash();
    }
  }
  else if (screen_id == PIDSettingID) // PID设置
  {
    if (control_id == 4 && state == 1) // 恢复默认值
    {
      xPT100PID.Kp = 200;
      xPT100PID.Ki = 1;
      xPT100PID.Kd = 10;
      SetTextFloat(PIDSettingID, 1, xPT100PID.Kp, 2, 1);
      SetTextFloat(PIDSettingID, 2, xPT100PID.Ki, 2, 1);
      SetTextFloat(PIDSettingID, 3, xPT100PID.Kd, 2, 1);
    }
    else if (control_id == 5 && state == 1) // 返回
    {
      FlashWriteALL();
    }
  }
}
