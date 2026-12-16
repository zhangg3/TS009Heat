#include "myCommand.h"
uint8_t txData[8] = {0xF1, 0x01};
#define Flash_BYTES_ADDRESS 0X08028000

void SendQueryCommand() // CAN发送查询命令
{
	static uint8_t cnt = 0;
	cnt = !cnt;
	if (cnt) // 交替查询传感器值和风扇状态，避免CAN总线拥堵
	{
		/* 发送位移和压力查询命令 */
		SendQueryLctCommand();
		SendQueryAirPrsCommand();

		/* 发送温度查询命令 */
		SendPT100Command();
	}
	else // 查询风扇状态和功率输出值
	{
		SendQueryFanState();
		SendQueryPowerOutputValue(1);
		SendQueryPowerOutputValue(2);

		SendQueryPowerOutputValue(3);
		SendQueryPowerOutputValue(4);
	}
}

/*             PT100传感器指令               */
void SendPT100Command()
{
	txData[0] = 0xF4;
	txData[1] = 0x01;
	txData[2] = 0x01;
	CAN_TX_Message(PT100StdID, txData, 8);
}

/*             位移传感器指令               */
void SendQueryLctCommand() // 查询位移传感器值
{
	txData[0] = 0xF1;
	txData[1] = 0x01;
	CAN_TX_Message(lctStdID, txData, 8);
	delay_ms(5);
}
void SendSetLctZeroCommand()//设置位移传感器当前值为0
{
	txData[0] = 0xF1;
	txData[1] = 0x02;
	CAN_TX_Message(lctStdID, txData, 8);
	delay_ms(5);
}
/*             气压传感器指令               */
void SendQueryAirPrsCommand()
{
	txData[0] = 0xF1;
	txData[1] = 0x01;
	CAN_TX_Message(SensorStdID, txData, 8);
	delay_ms(5);
}
void SendQueryVoltCommand() // 校准查询命令
{
	/* 发送电压查询命令 */
	txData[0] = 0xF1;
	txData[1] = 0x02;
	CAN_TX_Message(SensorStdID, txData, 8);
	delay_ms(5);
}
void SendAirPrsCoeff() // 发送气压传感器校准系数
{
	txData[0] = 0xF1;
	txData[1] = 0x03;
	memcpy(&txData[3], &xAirPrs.coeff, 4);
	CAN_TX_Message(SensorStdID, txData, 8);
	delay_ms(5);
}
void SendAirPrsZero() // 发送气压传感器零点校准
{
	txData[0] = 0xF1;
	txData[1] = 0x04;
	memcpy(&txData[3], &xAirPrs.zero, 4);
	CAN_TX_Message(SensorStdID, txData, 8);
	delay_ms(5);
}
void SendAirPrsWriteFlash() // 发送气压传感器保存校准参数命令
{
	txData[0] = 0xF1;
	txData[1] = 0x05;
	CAN_TX_Message(SensorStdID, txData, 8);
	delay_ms(5);
}

/*            功率输出传感器指令             */
void SendQueryFanState() // 查询风扇状态
{
	txData[0] = 0xF2;
	txData[1] = 0x01;
	CAN_TX_Message(0x00F, txData, 8);
	delay_ms(5);
}
void SendPowerOutput(float value) // 发送设置功率输出命令
{
	txData[0] = 0xF3;
	txData[1] = 0x01;

	memcpy(&txData[3], &value, sizeof(value));
	CAN_TX_Message(0x00F, txData, 8);
	delay_ms(5);
}

/*
 *ch1-4：4路通道单独功率
 *ch5：4路通道总功率
 */
void SendQueryPowerOutputValue(uint8_t ch) // 查询功率输出命令
{
	txData[0] = 0xF4;
	txData[1] = 0x01;
	txData[2] = ch;
	CAN_TX_Message(0x00F, txData, 8);
	delay_ms(5);
}

void FlashReadALL()
{
	uint16_t offset = 0;
	uint16_t bytes[6];
	stmflash_read(Flash_BYTES_ADDRESS, bytes, sizeof(bytes) / sizeof(bytes[0]));
	if (bytes[0] == 0xffff)
		return;
	memcpy(&xPT100PID.Kp, &bytes[offset], sizeof(float));
	offset += sizeof(float) / sizeof(uint16_t);
	memcpy(&xPT100PID.Ki, &bytes[offset], sizeof(float));
	offset += sizeof(float) / sizeof(uint16_t);
	memcpy(&xPT100PID.Kd, &bytes[offset], sizeof(float));
	delay_ms(100);
	SetTextFloat(PIDSettingID, 1, xPT100PID.Kp, 2, 1);
	SetTextFloat(PIDSettingID, 2, xPT100PID.Ki, 2, 1);
	SetTextFloat(PIDSettingID, 3, xPT100PID.Kd, 2, 1);
}
void FlashWriteALL()
{
	uint16_t offset = 0;
	uint16_t bytes[6];
	memcpy(&bytes[offset], &xPT100PID.Kp, sizeof(float));
	offset += sizeof(float) / sizeof(uint16_t);
	memcpy(&bytes[offset], &xPT100PID.Ki, sizeof(float));
	offset += sizeof(float) / sizeof(uint16_t);
	memcpy(&bytes[offset], &xPT100PID.Kd, sizeof(float));
	offset += sizeof(float) / sizeof(uint16_t);
	stmflash_write(Flash_BYTES_ADDRESS, bytes, offset);
	delay_ms(100);
}