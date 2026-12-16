/*
 * dp_pid.h
 *
 *  Created on: Jun 5, 2026
 *      Author: 11481
 */

#ifndef APP_DP_PID_H_
#define APP_DP_PID_H_

struct PID_STRUCT
{
	float Kp; // 输入:比例
	float Ki; // 输入:积分
	float Kd; // 输入:微分

	float Ek_0; // 计算值:Error[k-0],本次误差
	float Ek_1; // 计算值:Error[k-1],前一次误差
	float Ek_2; // 计算值:Error[k-2],前二次误差

	float summerErro;
	float Inc;	  // 计算值:增量值
	float Output; // 计算值:PID输出值

	float OutMax; // 输入:PID输出最大值
	float OutMin; // 输入:PID输出最小值
};
extern struct PID_STRUCT xPT100PID; // PID结构体
void pid_init_PT100(struct PID_STRUCT *p);
void pid_clc(struct PID_STRUCT *p);
void pid_calc(struct PID_STRUCT *p, float setValue, float currentValue);
void pid_calc_Location(struct PID_STRUCT *p, float set_temp, float now_temp);
void pid_calc_delta(struct PID_STRUCT *p, float set_temp, float now_temp);

#endif /* APP_DP_PID_H_ */
