#include "TS009_Exeperiment.h"
#include "math.h"
#include "blueSendData.h"
#include "ScreenHeader.h"
LINE_Float_STRUCT Line1 =
    {
        .color = 0xbbbb,
        .QUXIAN_L_UP_X = 51,
        .QUXIAN_L_UP_Y = 143,
        .QUXIAN_R_DOWN_X = 328,
        .QUXIAN_R_DOWN_Y = 370,
};

LINE_Float_STRUCT Line =
    {
        .color = 0xbbbb,
        .QUXIAN_L_UP_X = 47,
        .QUXIAN_L_UP_Y = 262,
        .QUXIAN_R_DOWN_X = 324,
        .QUXIAN_R_DOWN_Y = 450,
};

char byteArray[50];
float test1Location[200], test1Tmpt[200], test1AirPrs[200];
float test1LctArray[3][200], test1TmptArray[3][200], test1AirPrsArray[3][200];         // 0:等温实验，1:等容实验，2:等压实验
int16_t volumeGroupArray[20][100], tmptGroupArray[20][100], airPrsGroupArray[20][100]; // 保存数组
int16_t volumeArray[100], tmptArray[100], airPrsArray[100];                            // 保存数组

int16_t test1Count = 0, test1Group = 0, test1CountArray[20], checkGroup = 0;
uint8_t PT100HeatBtnState, PT100CoolBtnState, FanBtnState;

int16_t *Xcoord = volumeArray;
int16_t *Ycoord = airPrsArray;
int16_t (*XSaveCoord)[100] = volumeGroupArray;
int16_t (*YSaveCoord)[100] = airPrsGroupArray;

uint8_t expStartFlag = 0;
float distanceInterval = 10, maxLct = 1000;

void TS009_ExeperimentNotifyButton(uint16_t screen_id, uint16_t control_id, uint8_t state)
{
    if (screen_id == MainTestID) // 实验界面
    {
        if (control_id == 7 && state == 1) // 清空表格
        {
            Record_Clear(MainTestID, 1);
            Clear_quxian(MainTestID,18);
            test1Count = 0; // 实验数据个数清零
        }
        else if (control_id == 10 && state == 1) // 显示数据
        {
            RecordShowTest1Save(checkGroup); // 显示当前实验组数据
            SetTextFloat(DataCurveID, 2, checkGroup + 1, 0, 1);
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
            RecordDataAdd();
        }
        else if (control_id == 22 && state == 1) // 撤销
        {
            if (test1Count == 0)
                return; // 撤销点数不够返回
            test1Count--;
            Record_Delete(MainTestID, 1, test1Count); // 删除最后一行
            Record_SetOffset(MainTestID, 1, 9999);    // 表格滚动到最新数据
            Write_quxian_int16_auto_Color(MainTestID, 18, Xcoord, Ycoord, test1Count, &Line);
        }
        else if (control_id == 23)
        {
            if (state == 1)
            {
                SetSubScreen(CollcetPopup_ScreenID);
                Record_Clear(MainTestID, 1);
                test1Count = 0; // 清空数据
                expStartFlag = 1;

                RecordDataAdd();             // 数据录入
                lastLocation = displacement; // 更新上一次位置
            }
            else if (state == 0)
            {
                expStartFlag = 0;
            }
        }
    }
    else if (screen_id == SavePopupID) // 弹窗
    {
        if (control_id == 5 && state == 1) // 实验组减少
        {
            test1Group--;
            if (test1Group < 0)
                test1Group = 20 - 1;
            SetTextFloat(SavePopupID, 2, test1Group + 1, 0, 1);
        }
        else if (control_id == 6 && state == 1) // 实验组增加
        {
            test1Group++;
            if (test1Group > 20 - 1)
                test1Group = 0;
            SetTextFloat(SavePopupID, 2, test1Group + 1, 0, 1);
        }
        else if (control_id == 3 && state == 1) // 确认
        {
            checkGroup = test1Group;
            test1CountArray[test1Group] = test1Count;                                        // 保存当前实验组数据个数
            memcpy(volumeGroupArray[test1Group], volumeArray, sizeof(int16_t) * test1Count); // 保存电机位置数据
            memcpy(tmptGroupArray[test1Group], tmptArray, sizeof(int16_t) * test1Count);     // 保存温度数据
            memcpy(airPrsGroupArray[test1Group], airPrsArray, sizeof(int16_t) * test1Count); // 保存空气压力数据
        }
    }
    else if (screen_id == DataCurveID) // 实验1数据界面
    {
        if (control_id == 4 && state == 1) // 上一组
        {
            checkGroup--;
            if (checkGroup < 0)
                checkGroup = 20 - 1;
            SetTextFloat(DataCurveID, 2, checkGroup + 1, 0, 1);
            RecordShowTest1Save(checkGroup); // 显示当前实验组数据
        }
        else if (control_id == 5 && state == 1) // 下一组
        {
            checkGroup++;
            if (checkGroup > 20 - 1)
                checkGroup = 0;
            SetTextFloat(DataCurveID, 2, checkGroup + 1, 0, 1);
            RecordShowTest1Save(checkGroup); // 显示当前实验组数据
        }
    }
    else if (screen_id == BlueSendChooseID) // 蓝牙发送弹窗
    {
         /* 发送单组数据  */
        if (control_id == 2 && state == 1)
        {
            if (ble_connect_state_esp32_return == 0)
            {
                SetSubScreen(BluetoothNotOpenID);
                return;
            }
            transferGroup = checkGroup; // 发送组为当前显示组
            fastSendDataInit(&myFastTestSet[checkGroup]);

            esp32State = ESP32_BLUE_TEST1_SIMPLE_STATE;
            // SetScreen(SaveData_ScreenID);
            SetSubScreen(BluetoothTransferringID);
        }
        /* 发送所有数据  */
        if (control_id == 3 && state == 1)
        {
            if (ble_connect_state_esp32_return == 0)
            {
                SetSubScreen(BluetoothNotOpenID);
                return;
            }
            for (uint8_t i = 0; i < 20; i++)
            {
                fastSendDataInit(&myFastTestSet[i]);
            }
            transferGroup = 0;

            esp32State = ESP32_BLUE_SENDTEST1_STATE;
            // SetScreen(SaveData_ScreenID);
            SetSubScreen(BluetoothTransferringID);
        }
        if (control_id == 4 && state == 1)
        {
            SetScreen(lastScreen);
        }
    }
}

void TS009Exp_NotifyText(uint16 screen_id, uint16 control_id, uint8 *str)
{
    float value = atof((char *)str);
    if (screen_id == CollcetPopup_ScreenID)
    {
        if (control_id == 3)
        {
            distanceInterval = value;
            maxLct = 100 * distanceInterval;
            SetTextFloat(CollcetPopup_ScreenID, 4, maxLct, 0, 1);
        }
    }
}

void TS009Exp_NotifyMenu(uint16 screen_id, uint16 control_id, uint8 item, uint8 state)
{
    if ((screen_id == MainTestID) && state == 0)
    {
        if (control_id == 16)
        {
            if (item == 0) // V
            {
                Xcoord = volumeArray;
            }
            else if (item == 1) // T
            {
                Xcoord = tmptArray;
            }
            Clear_quxian(MainTestID, 18);
            Write_quxian_int16_auto_Color(MainTestID, 18, Xcoord, Ycoord, test1Count, &Line);
        }
        else if (control_id == 15)
        {
            if (item == 0) // P
            {
                Ycoord = airPrsArray;
            }
            else if (item == 1) // V
            {
                Ycoord = volumeArray;
            }
            Clear_quxian(MainTestID, 18);
            Write_quxian_int16_auto_Color(MainTestID, 18, Xcoord, Ycoord, test1Count, &Line);
        }
    }
    else if ((screen_id == DataCurveID) && state == 0)
    {
        if (control_id == 16)
        {
            if (item == 0) // V
            {
                XSaveCoord = volumeGroupArray;
            }
            else if (item == 1) // T
            {
                XSaveCoord = tmptGroupArray;
            }
            Clear_quxian(DataCurveID, 18);
            Write_quxian_int16_auto_Color(DataCurveID, 18, XSaveCoord[checkGroup], YSaveCoord[checkGroup],
                                          test1CountArray[checkGroup], &Line1);
        }
        else if (control_id == 15)
        {
            if (item == 0) // P
            {
                YSaveCoord = airPrsGroupArray;
            }
            else if (item == 1) // V
            {
                YSaveCoord = volumeGroupArray;
            }
            Clear_quxian(DataCurveID, 18);
            Write_quxian_int16_auto_Color(DataCurveID, 18, XSaveCoord[checkGroup], YSaveCoord[checkGroup],
                                          test1CountArray[checkGroup], &Line1);
        }
    }
}

void RecordDataAdd()
{
    if (test1Count >= 100)
        return;

    volumeArray[test1Count] = round(remainVolume * 100);
    tmptArray[test1Count] = round(tmpt * 100);
    airPrsArray[test1Count] = round(airPrs * 10);

    snprintf(byteArray, sizeof(byteArray), "%d;%.2f;%.2f;%.1f",
             test1Count + 1, volumeArray[test1Count] / 100.0, tmptArray[test1Count] / 100.0, airPrsArray[test1Count] / 10.0);

    Record_Add(MainTestID, 1, (uint8 *)byteArray);
    Record_SetOffset(MainTestID, 1, 9999);
    test1Count++;
    Write_quxian_int16_auto_Color(MainTestID, 18, Xcoord, Ycoord, test1Count, &Line);
}

void RecordShowTest1Save(int16 group) // 显示实验1数据
{
    Record_Clear(DataCurveID, 1);
    for (uint16 i = 0; i < test1CountArray[group]; i++)
    {
        snprintf(byteArray, sizeof(byteArray), "%d;%.2f;%.2f;%.1f",
                 i + 1, volumeGroupArray[group][i] / 100.0, tmptGroupArray[group][i] / 100.0, airPrsGroupArray[group][i] / 10.0);
        Record_Add(DataCurveID, 1, (uint8 *)byteArray); // 表格更新内容
    }
    Clear_quxian(DataCurveID, 18);
    Write_quxian_int16_auto_Color(DataCurveID, 18, XSaveCoord[group], YSaveCoord[group], test1CountArray[group], &Line1);
}

/*  主实验  */
void TS009_Experiment()
{
    if (expStartFlag == 1)
    {
        if (test1Count >= 100)
        {
            expStartFlag = 0;                  // 停止实验
            SetButtonValue(MainTestID, 23, 0); // 按钮恢复
            return;
        }
        if (fabs(displacement - lastLocation) >= distanceInterval)
        {
            RecordDataAdd();
            lastLocation = displacement; // 更新上一次位置
        }
    }
}
