#include "UpdateUI.h"
#include "hmi_driver.h"
#include "delay.h"
#include "can.h"
#include "ScreenHeader.h"
#include "TS009_Exeperiment.h"

uint8_t time1ms = 0, time50ms = 0, time200ms = 0, time1S = 0, time50ms2, time100ms, time50ms10, time500ms;
uint8_t CanPt100ReturnTime = 3, CanLctReturnTime = 3, CanPrsReturnTime = 3;
uint8_t erroTime, fanBit, fan1State = 0, fan2State = 0, fan3State = 0, fan4State = 0;

float displacement = 0, airPrs = 0, tmpt = 0, airPrsVolt = 0, setOutputValue = 0, outputValue = 0, power[5];
float lastLocation = 0;
float PT100SetTmpt = 40;
float remainVolume = 0;
float filmTmpt = 0; // 薄膜温度
/**
 * @brief 定时器4周期 elapsed 回调函数
 *        当定时器4周期到达时会被调用
 */
void MyTimer4PeriodElapsedCallback()
{
	time50ms++;
	time50ms2++;
	time1S++;
	time50ms10++;
	/* 当计数器达到4次（即200ms）时，设置200ms标志位为1 */
	if (time50ms2 >= 2)
	{
		time100ms = 1;
		time50ms2 = 0;
	}
	if (time50ms >= 4)
	{
		time200ms = 1;
		time50ms = 0;
	}
	if (time50ms10 >= 10)
	{
		time500ms = 1;
		time50ms10 = 0;
	}
	if (time1S >= 20)
	{
		time1S = 0;
		erroTime = (erroTime + 1) % 200;
		if (CanPt100ReturnTime < 3)
		{
			CanPt100ReturnTime++; // 超越3s
		}
		if (CanLctReturnTime < 3)
		{
			CanLctReturnTime++; // 超越3s
		}
		if (CanPt100ReturnTime < 3)
		{
			CanPt100ReturnTime++; // 超越3s
		}
	}
}

/* 定时器3用于加热输出 */
void MyTimer3PeriodElapsedCallback()
{
	time1ms++;
	if (time1ms >= 100)
		time1ms = 0;
	if (PT100HeatBtnState == 1) // 加热状态
	{
		if (time1ms < xPT100PID.Output)
		{
			HeatPowerON;
		}
		else
		{
			HeatPowerOFF;
		}
	}
}
/**
 * 定时器函数
 * 用于处理定时器事件，更新UI界面
 */
void timer()
{
	if (time100ms == 1)
	{
		time100ms = 0;
		time50ms2 = 0;
		SendQueryCommand(); // 发送查询命令
	}
	if (time200ms == 1) // 检查200ms定时标志是否置位
	{
		time200ms = 0; // 清除200ms定时标志
		time50ms = 0;  // 清除50ms定时标志
		UpdateUI();	   // 更新用户界面显示
		TS009_Experiment();//自动采集

		if (currentScreen == ParamCalibrID)
		{
			SendQueryVoltCommand();
		}
	}
	if (time500ms == 1)
	{
		time500ms = 0;
		time50ms10 = 0;
		PT100HeatingPID();
	}
}

void UpdateUI()
{
	/* 更新传感器值 */
	SetTextFloat(MainTestID, 4, tmpt, 2, 1);
	SetTextFloat(MainTestID, 6, airPrs, 1, 1);
	SetTextFloat(MainTestID, 13, displacement, 2, 1);
	remainVolume = (171.6733 - (displacement / 10) * 8.89324);

	/* 更新校准界面电压值 */
	if (currentScreen == ParamCalibrID)
	{
		SetTextFloat(currentScreen, 3, airPrsVolt, 3, 1);
	}
}

void PT100HeatingPID()
{
	if (PT100HeatBtnState == 1 || PT100CoolBtnState == 1) // 加热或者降温状态开启PID只是输出值不一样
	{
		if (tmpt <= PT100SetTmpt - 5) // 低于5摄氏度满功率
		{
			xPT100PID.Output = xPT100PID.OutMax;
		}
		else if (tmpt >= PT100SetTmpt + 5) // 高于5摄氏度无输出
		{
			xPT100PID.Output = xPT100PID.OutMin;
		}
		else
			pid_calc_delta(&xPT100PID, PT100SetTmpt, tmpt);
		SendPowerOutput(xPT100PID.Output);
	}
}
