#include "dp_pid.h"

struct PID_STRUCT xPT100PID = // 铷光灯PID结构体
	{
		.Ek_0 = 0, //  Error[k-0]
		.Ek_1 = 0, //  Error[k-1]
		.Ek_2 = 0, //  Error[k-2]

		.Kp = 200, // 比例系数P
		.Ki = 1,   // 积分时间I  0.2
		.Kd = 10,  // 微分时间D  0.2

		.Inc = 0,
		.Output = 0,

		.OutMax = 0,
		.OutMin = -100,
};

/*                     Rb PID初始化                    */
void pid_init_PT100(struct PID_STRUCT *p)
{
	p->Ek_0 = 0; //  Error[k-0]
	p->Ek_1 = 0; //  Error[k-1]
	p->Ek_2 = 0; //  Error[k-2]

	p->Kp = 20.00;	// 比例系数P
	p->Ki = 0.200;	// 积分时间I  0.2
	p->Kd = 100.00; // 微分时间D  0.2

	p->Inc = 0;
	p->Output = 0;

	p->OutMax = 100;
	p->OutMin = 0;
}

/*               清除PID计算中的缓存                  */
void pid_clc(struct PID_STRUCT *p)
{
	p->Ek_0 = 0; //  Error[k]
	p->Ek_1 = 0; //  Error[k-1]
	p->Ek_2 = 0; //  Error[k-2]
	p->Inc = 0;
	p->Output = 0;
	p->summerErro = 0;
}
float ep, ei, ed;
/*                增量式PID输出计算                        */
void pid_calc(struct PID_STRUCT *p, float setValue, float currentValue)
{
	p->Ek_0 = setValue - currentValue; // 计算误差
	ep = p->Ek_0;
	ei = p->Ek_0 - p->Ek_1;
	ed = p->Ek_0 - 2 * p->Ek_1 + p->Ek_2;
	p->Inc = (p->Kp) * ep + (p->Ki) * ei + (p->Kd) * ed;
	p->Output += p->Inc; // 计算输出
	if (p->Output > p->OutMax)
		p->Output = p->OutMax; // 最大限幅
	if (p->Output < p->OutMin)
		p->Output = p->OutMin; // 最小限幅

	p->Ek_2 = p->Ek_1; // 保存误差
	p->Ek_1 = p->Ek_0; // 保存误差
}

float dError;
/*                 位置式PID计算                           */
void pid_calc_Location(struct PID_STRUCT *p, float set_temp, float now_temp) // pid计算  set_temp 为设定的温度  now_temp  代表实际输入的当前温度值  0 - 100的输出值
{
	float temp;
	p->Ek_0 = set_temp - now_temp; // 偏差
	p->summerErro += p->Ek_0;
	dError = p->Ek_1 - p->Ek_2; // 当前微分
	p->Ek_2 = p->Ek_1;
	p->Ek_1 = p->Ek_0;
	if (p->summerErro > 600)
		p->summerErro = 600; // ??
	else if (p->summerErro < -600)
		p->summerErro = -600; // ??
	temp = (int)(((p->Kp) * p->Ek_0) + (p->Ki * p->summerErro) + (p->Kd * dError));
	// temp_pid  =  (int)(temp_pid * 0.5) ;//输出比例控制
	if (temp > p->OutMax)
		p->Output = p->OutMax; // 最大限幅
	else if (temp < p->OutMin)
		p->Output = p->OutMin; // 最小限幅
	else
		p->Output = temp;
}
static float p1, i1, d1;
/*               增量式PID计算                           */
void pid_calc_delta(struct PID_STRUCT *p, float set_temp, float now_temp)
{
	p->Ek_0 = set_temp - now_temp;
	p1 = p->Ek_0 - p->Ek_1;
	i1 = p->Ki * p->Ek_0;
	d1 = p->Kd * (p->Ek_0 - 2 * p->Ek_1 + p->Ek_2);
	p->Inc = p->Kp * (p->Ek_0 - p->Ek_1) + p->Ki * p->Ek_0 + p->Kd * (p->Ek_0 - 2 * p->Ek_1 + p->Ek_2);

	p->Ek_2 = p->Ek_1;
	p->Ek_1 = p->Ek_0;

	float u = p->Output + p->Inc;

	if (u > p->OutMax)
		u = p->OutMax;
	else if (u < p->OutMin)
		u = p->OutMin;

	p->Output = u;
}

