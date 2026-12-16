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

void TS009_ExeperimentNotifyButton(uint16_t screen_id, uint16_t control_id, uint8_t state);

void RecordShowTest1Save(int16 group);

#endif /* APP_TS009_EXEPERIMENT_H_ */
