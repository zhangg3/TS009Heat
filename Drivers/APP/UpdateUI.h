#ifndef UPDATEUI_H
#define UPDATEUI_H
#include <stdint.h>
#include "string.h"

#define HeatPowerON HAL_GPIO_WritePin(POWER_EN_GPIO_Port, POWER_EN_Pin, GPIO_PIN_SET);
#define HeatPowerOFF HAL_GPIO_WritePin(POWER_EN_GPIO_Port, POWER_EN_Pin, GPIO_PIN_RESET);

extern uint8_t time50ms, erroTime, fanBit, fan1State, fan2State, fan3State, fan4State;
extern uint8_t CanPt100ReturnTime, CanLctReturnTime, CanPrsReturnTime;
extern float displacement, airPrs, tmpt, airPrsVolt, setOutputValue, outputValue, power[5];
extern float PT100SetTmpt;
extern float remainVolume, filmTmpt;
extern int16_t test1Count, test1Group, test1CountArray[3];

void MyTimer4PeriodElapsedCallback();
void MyTimer3PeriodElapsedCallback();
void UpdateUI();
void PT100HeatingPID();
void timer();

#endif
