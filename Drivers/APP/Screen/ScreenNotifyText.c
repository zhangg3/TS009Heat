#include "ScreenHeader.h"
#include "TS009_Exeperiment.h"
void NotifyText(uint16 screen_id, uint16 control_id, uint8 *str)
{
    float value;
    value = atof((char *)str);
    TS009Exp_NotifyText(screen_id, control_id, str);
    if (screen_id == BluetoothConfigID)
    {
        if (control_id == 3) // 更改蓝牙名称
        {
            memcpy(ble_name, str, strlen((char *)str));
            stm32_to_esp32_data(ble_name_set, ble_name, strlen((char *)str), esp32_stm32);
        }
        else if (control_id == 4) // 更改mac地址
        {
            memcpy(ble_mac, str, strlen((char *)str));
            stm32_to_esp32_data(ble_mac_set, ble_mac, strlen((char *)str), esp32_stm32);
        }
    }
    else if (screen_id == ParamCalibrID) // 校准界面
    {
        if (control_id == 10)
        {
            xAirPrs.x1 = value;
        }
        else if (control_id == 11)
        {
            xAirPrs.y1 = value;
        }
        else if (control_id == 12)
        {
            xAirPrs.x2 = value;
        }
        else if (control_id == 13)
        {
            xAirPrs.y2 = value;
        }
    }
    else if (screen_id == MainTestID)
    {
        if (control_id == 8)
        {
            PT100SetTmpt = value;
        }
    }
    else if (screen_id == PIDSettingID)
    {
        if (control_id == 1)
        {
            xPT100PID.Kp = value;
        }
        else if (control_id == 2)
        {
            xPT100PID.Ki = value;
        }
        else if (control_id == 3)
        {
            xPT100PID.Kd = value;
        }
    }
}