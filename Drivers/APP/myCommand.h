/*
 * command.h
 *
 *  Created on: May 27, 2026
 *      Author: 11481
 */

#ifndef APP_MYCOMMAND_H_
#define APP_MYCOMMAND_H_

#include "ScreenHeader.h"
#include "dp_pid.h"
#include "stmflash.h"

#define PT100StdID 0x001
#define lctStdID 0x00D
#define SensorStdID 0x00E

void SendQueryCommand();
void SendPT100Command();
void SendQueryLctCommand();
void SendSetLctZeroCommand();//设置位移传感器当前值为0
void SendQueryAirPrsCommand();
void SendQueryVoltCommand();
void SendAirPrsCoeff();
void SendAirPrsZero();
void SendAirPrsWriteFlash();
void SendQueryFanState();
void SendPowerOutput(float value);
void SendQueryPowerOutputValue(uint8_t ch);
void FlashReadALL();
void FlashWriteALL();
#endif /* APP_MYCOMMAND_H_ */
