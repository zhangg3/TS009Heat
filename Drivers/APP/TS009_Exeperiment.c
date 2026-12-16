#include "TS009_Exeperiment.h"

LINE_Float_STRUCT Line1 =
    {
        .color = 0xbbbb,
        .QUXIAN_L_UP_X = 28,
        .QUXIAN_L_UP_Y = 67,
        .QUXIAN_R_DOWN_X = 372,
        .QUXIAN_R_DOWN_Y = 411,
};
char byteArray[50];

void TS009_ExeperimentNotifyButton(uint16_t screen_id, uint16_t control_id, uint8_t state)
{
    if (screen_id == MainTestID) // 实验界面
    {
        if (control_id == 7 && state == 1) // 清空表格
        {
            Record_Clear(MainTestID, 1);
            test1Count = 0; // 实验数据个数清零
        }
        else if (control_id == 10 && state == 1) // 显示数据
        {
            test1Group = 0;
            RecordShowTest1Save(0); // 显示当前实验组数据
            SetTextValue(DataCurveID, 3, (uchar *)"等温实验");
        }
        else if (control_id == 3) // 加热控制
        {
            HeatPowerOFF;              // 关闭加热
            PT100HeatBtnState = state; // 加热状态
            pid_clc(&xPT100PID);       // PID参数清空

            if (PT100HeatBtnState == 1)
            {
                xPT100PID.OutMax = 100;
                xPT100PID.OutMin = 0;
            }
        }
        else if (control_id == 11) // 风扇开关
        {
            FanBtnState = state;
            if (state)
                FanON;
            else
                FanOFF;
        }
        /*  数据录入  */
        else if (control_id == 21 && state == 1)
        {
            if (test1Count >= 200)
                return;
            test1Location[test1Count] = remainVolume;
            test1Tmpt[test1Count] = tmpt;
            test1AirPrs[test1Count] = airPrs;
            snprintf(byteArray, sizeof(byteArray), "%d;%.2f;%.2f;%.1f",
                     test1Count + 1, test1Location[test1Count], test1Tmpt[test1Count], test1AirPrs[test1Count]);
            Record_Add(MainTestID, 1, (uint8 *)byteArray);
            Record_SetOffset(MainTestID, 1, 9999);
            test1Count++;
        }
        else if (control_id == 22 && state == 1) // 撤销
        {
            if (test1Count == 0)
                return; // 撤销点数不够返回
            test1Count--;
            Record_Delete(MainTestID, 1, test1Count); // 删除最后一行
            Record_SetOffset(MainTestID, 1, 9999);    // 表格滚动到最新数据
        }
    }
    else if (screen_id == SavePopupID) // 弹窗
    {
        if (control_id == 5 && state == 1) // 实验组减少
        {
            test1Group--;
            if (test1Group < 0)
                test1Group = 2;
            SetTextValue(SavePopupID, 2, (uchar *)(test1Group == Isothermal ? "等温实验" : (test1Group == Isochoric ? "等容实验" : "等压实验")));
        }
        else if (control_id == 6 && state == 1) // 实验组增加
        {
            test1Group++;
            if (test1Group > 2)
                test1Group = 0;
            SetTextValue(SavePopupID, 2, (uchar *)(test1Group == Isothermal ? "等温实验" : (test1Group == Isochoric ? "等容实验" : "等压实验")));
        }
        else if (control_id == 3 && state == 1) // 确认
        {
            test1CountArray[test1Group] = test1Count;                                      // 保存当前实验组数据个数
            memcpy(test1LctArray[test1Group], test1Location, sizeof(float) * test1Count);  // 保存电机位置数据
            memcpy(test1TmptArray[test1Group], test1Tmpt, sizeof(float) * test1Count);     // 保存温度数据
            memcpy(test1AirPrsArray[test1Group], test1AirPrs, sizeof(float) * test1Count); // 保存空气压力数据
        }
    }
    else if (screen_id == DataCurveID) // 实验1数据界面
    {
        if (control_id == 4 && state == 1) // 返回
        {
            test1Group = 0;
            SetTextValue(DataCurveID, 3, (uchar *)"等温实验");
            RecordShowTest1Save(Isothermal); // 显示当前实验组数据
        }
        else if (control_id == 5 && state == 1) // 返回
        {
            test1Group = 1;
            SetTextValue(DataCurveID, 3, (uchar *)"等容实验");
            RecordShowTest1Save(Isochoric); // 显示当前实验组数据
        }
        else if (control_id == 6 && state == 1) // 返回
        {
            test1Group = 2;
            SetTextValue(DataCurveID, 3, (uchar *)"等压实验");
            RecordShowTest1Save(Isobaric); // 显示当前实验组数据
        }
    }
    else if (screen_id == BlueSendChooseID) // 蓝牙发送弹窗
    {
        if (control_id == 3 && state == 1) // 发送全部组
        {
            if (ble_connect_state_esp32_return == 0)
            {
                SetSubScreen(BluetoothNotOpenID);
                return;
            }
            Test1InitALL();
            esp32State = ESP32_BLUE_SENDTEST1_STATE;
            SetScreen(DataCurveID);
            SetSubScreen(BluetoothTransferringID);
        }
        else if (control_id == 2 && state == 1) // 发送当前组
        {
            if (ble_connect_state_esp32_return == 0)
            {
                SetSubScreen(BluetoothNotOpenID);
                return;
            }
            Test1InitALL();
            esp32State = ESP32_BLUE_TEST1_SIMPLE_STATE;
            SetScreen(DataCurveID);
            SetSubScreen(BluetoothTransferringID);
        }
    }
}


void RecordShowTest1Save(int16 group) // 显示实验1数据
{
  Record_Clear(DataCurveID, 1);
  for (uint16 i = 0; i < test1CountArray[group]; i++)
  {
    snprintf(byteArray, sizeof(byteArray), "%d;%.2f;%.2f;%.1f",
             i + 1, test1LctArray[group][i], test1TmptArray[group][i], test1AirPrsArray[group][i]);
    Record_Add(DataCurveID, 1, (uint8 *)byteArray); // 表格更新内容
  }
  Clear_quxian(DataCurveID, 2);
  if (group == Isothermal) // 绘制等温实验曲线
  {
    SetTextValue(DataCurveID, 10, (unsigned char *)"V");
    SetTextValue(DataCurveID, 11, (unsigned char *)"P");
    Write_quxian_Color(DataCurveID, 2, test1LctArray[group], test1AirPrsArray[group], test1CountArray[group], &Line1);
  }
  else if (group == Isochoric) // 绘制等容实验
  {
    SetTextValue(DataCurveID, 10, (unsigned char *)"T");
    SetTextValue(DataCurveID, 11, (unsigned char *)"P");
    Write_quxian_Color(DataCurveID, 2, test1TmptArray[group], test1AirPrsArray[group], test1CountArray[group], &Line1);
  }
  else if (group == Isobaric) // 绘制等压实验
  {
    SetTextValue(DataCurveID, 10, (unsigned char *)"V");
    SetTextValue(DataCurveID, 11, (unsigned char *)"T");
    Write_quxian_Color(DataCurveID, 2, test1LctArray[group], test1TmptArray[group], test1CountArray[group], &Line1);
  }
}
