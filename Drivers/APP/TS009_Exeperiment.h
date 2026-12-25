#ifndef APP_TS009_EXEPERIMENT_H_
#define APP_TS009_EXEPERIMENT_H_

#include "Screen.h"
#include "UpdateUI.h"
#include "hmi_driver.h"
#include "ScreenHeader.h"
#include "esp32.h"
#include "blueSendData.h"
#include "string.h"
#include "myCommand.h"

extern float test1Location[200], test1Tmpt[200], test1AirPrs[200];
extern float test1LctArray[3][200], test1TmptArray[3][200], test1AirPrsArray[3][200];         // 0:等温实验，1:等容实验，2:等压实验
extern int16_t volumeGroupArray[20][100], tmptGroupArray[20][100], airPrsGroupArray[20][100]; // 保存数组
extern uint8_t PT100HeatBtnState, PT100CoolBtnState, FanBtnState;
extern int16_t test1Count, test1Group, test1CountArray[20], checkGroup;

void TS009_ExeperimentNotifyButton(uint16_t screen_id, uint16_t control_id, uint8_t state);

void TS009Exp_NotifyText(uint16 screen_id, uint16 control_id, uint8 *str);

void TS009Exp_NotifyMenu(uint16 screen_id, uint16 control_id, uint8 item, uint8 state);

void RecordDataAdd();

void RecordShowTest1Save(int16 group);

void TS009_Experiment();


#endif /* APP_TS009_EXEPERIMENT_H_ */
