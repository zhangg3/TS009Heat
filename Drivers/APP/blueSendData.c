#include "blueSendData.h"
#include "esp32.h"
#include "string.h"
#include "Screen.h"
#include "ScreenHeader.h"
#include "TS009_Exeperiment.h"

const uint8_t Number_UTF_8[] = {0xE5, 0xBA, 0x8F, 0xE5, 0x8F, 0xB7};
const uint8_t Time_UTF_8[] = {0xE6, 0x97, 0xB6, 0xE9, 0x97, 0xB4, 0x28, 0x53, 0x29};										   // 时间
const uint8_t NiTmpt_UTF_8[] = {0xE6, 0xB8, 0xA9, 0xE5, 0xBA, 0xA6, 0x28, 0xE2, 0x84, 0x83, 0x29};							   // 镍丝温度
const uint8_t airPrsTmpt_UTF_8[] = {0xE6, 0xB0, 0x94, 0xE5, 0x8E, 0x8B, 0xE5, 0x80, 0xBC, 0x28, 0x6B, 0x50, 0x61, 0x29, 0x20}; // 气压值0x20空格
// const uint8_t lct_UTF_8[] = {0xE4, 0xBD, 0x93, 0xE7, 0xA7, 0xAF, 0x28, 0x6D, 0x6D, 0x29};									  // 位移
const uint8_t lct_UTF_8[] = {0xE4, 0xBD, 0x93, 0xE7, 0xA7, 0xAF, 0x28, 0x78, 0x31, 0x30, 0x2D, 0x36, 0x6d, 0x33, 0x29}; // 位移
int PVRow = 1, dataRow = 1;
uint8_t test1SendBlueState = 0;
uint8_t test2TitleSendState = 1;

TestSet test1Set0 = {0, 0, test1LctArray[0], test1TmptArray[0], test1AirPrsArray[0], NULL, &test1CountArray[0], 0, 0, Test1SendPacket, blueSendTest1Title, 0};
TestSet test1Set1 = {0, 0, test1LctArray[1], test1TmptArray[1], test1AirPrsArray[1], NULL, &test1CountArray[1], 0, 0, Test1SendPacket, blueSendTest1Title, 0};
TestSet test1Set2 = {0, 0, test1LctArray[2], test1TmptArray[2], test1AirPrsArray[2], NULL, &test1CountArray[2], 0, 0, Test1SendPacket, blueSendTest1Title, 0};

void blueSendTitleTmpt()
{
	uint8_t blueSendBuffer[200];
	uint8_t sendCount = 0;
	uint8_t strLength = 0;
	uint8_t str[200];

	ble_msg_send_state = 0;				// 清除标志位
	blueSendBuffer[sendCount++] = 0x01; // 编码方式
	// 行
	strLength = snprintf((char *)str, 199, "%d", dataRow);
	memcpy(&blueSendBuffer[sendCount], str, strLength);
	sendCount += strLength;

	// 第一列内容时间
	blueSendBuffer[sendCount++] = 0x2C; // 分隔符
	blueSendBuffer[sendCount++] = 0x31; // 第一列
	blueSendBuffer[sendCount++] = 0x2C; // 分隔符
	strLength = sizeof(Time_UTF_8);
	memcpy(&blueSendBuffer[sendCount], Time_UTF_8, strLength);
	sendCount += strLength;

	// 第二列内容位移
	blueSendBuffer[sendCount++] = 0x2C; // 分隔符
	blueSendBuffer[sendCount++] = 0x32; // 第二列
	blueSendBuffer[sendCount++] = 0x2C; // 分隔符
	strLength = sizeof(lct_UTF_8);
	memcpy(&blueSendBuffer[sendCount], lct_UTF_8, strLength);
	sendCount += strLength;

	// 第三列内容镍丝温度
	blueSendBuffer[sendCount++] = 0x2C; // 分隔符
	blueSendBuffer[sendCount++] = 0x33; // 第三列
	blueSendBuffer[sendCount++] = 0x2C; // 分隔符
	strLength = sizeof(NiTmpt_UTF_8);
	memcpy(&blueSendBuffer[sendCount], NiTmpt_UTF_8, strLength);
	sendCount += strLength;

	// 第四列内容气压值
	blueSendBuffer[sendCount++] = 0x2C; // 分隔符
	blueSendBuffer[sendCount++] = 0x34; // 第四列
	blueSendBuffer[sendCount++] = 0x2C; // 分隔符
	strLength = sizeof(airPrsTmpt_UTF_8);
	memcpy(&blueSendBuffer[sendCount], airPrsTmpt_UTF_8, strLength);
	sendCount += strLength;

	// 结束
	blueSendBuffer[sendCount++] = 0x0D; // 结束符
	blueSendBuffer[sendCount++] = 0x0A; //

	stm32_to_esp32_data(MiniProgramMsgSend, blueSendBuffer, sendCount, esp32_ble); // 发送标题文字
	erroTime = 0;
}

// dataRow 为显示的excel行数

void TestSendInit(TestSet *testSet)
{
	testSet->count = 0;
	testSet->firstSendZero = 0;
	testSet->finish = 0;
	testSet->sendTitleFinish = 0;	// 是否发送过标题
	testSet->haveSendTitleOnce = 0; // 是否发送过第一组数据
}
void Test1InitALL()
{
	TestSendInit(&test1Set0);
	TestSendInit(&test1Set1);
	TestSendInit(&test1Set2);

	dataRow = 1;
}
void blueSendTest1Title()
{
	uint8_t blueSendBuffer[200];
	uint8_t sendCount = 0;
	uint8_t strLength = 0;
	uint8_t str[200];

	blueSendBuffer[sendCount++] = 0x01; // 编码方式
	// 行
	strLength = snprintf((char *)str, 199, "%d", dataRow);
	memcpy(&blueSendBuffer[sendCount], str, strLength);
	sendCount += strLength;

	// 第一列内容时间
	blueSendBuffer[sendCount++] = 0x2C; // 分隔符
	blueSendBuffer[sendCount++] = 0x31; // 第一列
	blueSendBuffer[sendCount++] = 0x2C; // 分隔符
	strLength = sizeof(Number_UTF_8);
	memcpy(&blueSendBuffer[sendCount], Number_UTF_8, strLength);
	sendCount += strLength;

	// 第二列内容位移
	blueSendBuffer[sendCount++] = 0x2C; // 分隔符
	blueSendBuffer[sendCount++] = 0x32; // 第二列
	blueSendBuffer[sendCount++] = 0x2C; // 分隔符
	strLength = sizeof(lct_UTF_8);
	memcpy(&blueSendBuffer[sendCount], lct_UTF_8, strLength);
	sendCount += strLength;

	// 第三列内容镍丝温度
	blueSendBuffer[sendCount++] = 0x2C; // 分隔符
	blueSendBuffer[sendCount++] = 0x33; // 第三列
	blueSendBuffer[sendCount++] = 0x2C; // 分隔符
	strLength = sizeof(NiTmpt_UTF_8);
	memcpy(&blueSendBuffer[sendCount], NiTmpt_UTF_8, strLength);
	sendCount += strLength;

	// 第四列内容气压值
	blueSendBuffer[sendCount++] = 0x2C; // 分隔符
	blueSendBuffer[sendCount++] = 0x34; // 第四列
	blueSendBuffer[sendCount++] = 0x2C; // 分隔符
	strLength = sizeof(airPrsTmpt_UTF_8);
	memcpy(&blueSendBuffer[sendCount], airPrsTmpt_UTF_8, strLength);
	sendCount += strLength;

	// 结束
	blueSendBuffer[sendCount++] = 0x0D; // 结束符
	blueSendBuffer[sendCount++] = 0x0A; //

	ble_msg_send_state = 0;														   // 清除标志位
	stm32_to_esp32_data(MiniProgramMsgSend, blueSendBuffer, sendCount, esp32_ble); // 发送标题文字
	erroTime = 0;
}

void Test2SendPacket(TestSet *test2Set)
{
	uint8_t blueSendBuffer[200];
	uint8_t sendCount = 0;
	uint8_t strLength = 0;
	uint8_t str[200];
	erroTime = 0; // 清除错误计时
	blueSendBuffer[sendCount++] = 0x01;
	// 行
	strLength = snprintf((char *)str, 199, "%d", dataRow);
	memcpy(&blueSendBuffer[sendCount], str, strLength);
	sendCount += strLength;
	// 第一列内容时间
	blueSendBuffer[sendCount++] = 0x2C; // 分隔符
	blueSendBuffer[sendCount++] = 0x31; // 第一列
	blueSendBuffer[sendCount++] = 0x2C; // 分隔符
	strLength = snprintf((char *)str, 199, "%.3f", 0.001 * test2Set->itvTime[0] * test2Set->count);
	memcpy(&blueSendBuffer[sendCount], str, strLength);
	sendCount += strLength;

	// 第二列内容位移
	blueSendBuffer[sendCount++] = 0x2C; // 分隔符
	blueSendBuffer[sendCount++] = 0x32; // 第二列
	blueSendBuffer[sendCount++] = 0x2C; // 分隔符
	strLength = snprintf((char *)str, 199, "%.2f", 1.0 * test2Set->lctArray[test2Set->count]);
	memcpy(&blueSendBuffer[sendCount], str, strLength);
	sendCount += strLength;

	// 第三列内容镍丝
	blueSendBuffer[sendCount++] = 0x2C; // 分隔符
	blueSendBuffer[sendCount++] = 0x33; // 第二列
	blueSendBuffer[sendCount++] = 0x2C; // 分隔符
	strLength = snprintf((char *)str, 199, "%.2f", 1.0 * test2Set->tmptArray[test2Set->count]);
	memcpy(&blueSendBuffer[sendCount], str, strLength);
	sendCount += strLength;

	// 第四列内容气压
	blueSendBuffer[sendCount++] = 0x2C; // 分隔符
	blueSendBuffer[sendCount++] = 0x34; // 第二列
	blueSendBuffer[sendCount++] = 0x2C; // 分隔符
	strLength = snprintf((char *)str, 199, "%.1f", 1.0 * test2Set->airPrsArray[test2Set->count]);
	memcpy(&blueSendBuffer[sendCount], str, strLength);
	sendCount += strLength;
	// 第五列内容气压
	blueSendBuffer[sendCount++] = 0x2C; // 分隔符
	blueSendBuffer[sendCount++] = 0x35; // 第二列
	blueSendBuffer[sendCount++] = 0x2C; // 分隔符
	strLength = snprintf((char *)str, 199, "     ");
	memcpy(&blueSendBuffer[sendCount], str, strLength);
	sendCount += strLength;

	// 结束
	blueSendBuffer[sendCount++] = 0x0D; // 结束符
	blueSendBuffer[sendCount++] = 0x0A; //

	ble_msg_send_state = 0;														   // 清除接收标志位
	stm32_to_esp32_data(MiniProgramMsgSend, blueSendBuffer, sendCount, esp32_ble); // 发送标题文字
}

uint8_t BlueTestSendGroup(TestSet *testSet) // 发送一组数据
{
	if (testSet->finish == 1)
	{
		return 1; // 已经发送完成了
	}
	if (testSet->sendTitleFinish == 0) // 发送标题
	{
		if (testSet->haveSendTitleOnce == 0) // 是否发送过标题
		{
			testSet->sendTitle();
			testSet->haveSendTitleOnce = 1;
		}
		else if (ble_msg_send_state == 1) // 标题发送成功，准备发送数据
		{
			testSet->sendTitleFinish = 1; // 标记标题已经发送了
			ble_msg_send_state = 0;		  // 清除发送标志位
			erroTime = 0;				  // 清除错误计时
			dataRow++;
		}
		else if (testSet->haveSendTitleOnce == 1 && (ble_msg_send_state == 2 || erroTime >= 5)) // 发送过标题但标题发送失败，重新发送标题
		{
			ble_msg_send_state = 0; // 清除发送标志位
			erroTime = 0;			// 清除错误计时
			testSet->sendTitle();
		}
	}
	if (testSet->sendTitleFinish == 0) // 标题未发送完成，继续等待标题发送完成
	{
		return 0; // 未发送完成
	}

	if (testSet->finalCount[0] == 0) // 发送完成
	{
		testSet->finish = 1;
		ble_msg_send_state = 0; // 清除发送标志位
		erroTime = 0;			// 清除错误计时
		return 1;				// 没有数据，直接返回发送完成
	}
	if (testSet->count == 0 && testSet->firstSendZero == 0) // 第一组数据特殊处理，count为0时也发送
	{
		testSet->sendPacket(testSet);
		testSet->firstSendZero = 1; // 标记已经发送过第一组数据了
	}
	if (ble_msg_send_state == 2 || erroTime >= 5) // 发送失败,重新发送
	{
		ble_msg_send_state = 0; // 清除发送标志位
		erroTime = 0;			// 清除错误计时
		testSet->sendPacket(testSet);
	}
	else if (ble_msg_send_state == 1) // 发送成功，准备发送下一组
	{
		ble_msg_send_state = 0; // 清除发送标志位
		testSet->count++;
		dataRow++;
		if (testSet->count >= testSet->finalCount[0]) // 发送完成
		{
			testSet->finish = 1;
			ble_msg_send_state = 0; // 清除发送标志位
			erroTime = 0;			// 清除错误计时
			return 1;				// 发送完成
		}
		else // 发送未完成继续发送
		{
			testSet->sendPacket(testSet);
		}
	}
	return 0; // 发送未完成
}

void Test1SendPacket(TestSet *test1Set)
{
	uint8_t blueSendBuffer[200];
	uint8_t sendCount = 0;
	uint8_t strLength = 0;
	uint8_t str[200];
	erroTime = 0; // 清除错误计时
	blueSendBuffer[sendCount++] = 0x01;
	// 行
	strLength = snprintf((char *)str, 199, "%d", dataRow);
	memcpy(&blueSendBuffer[sendCount], str, strLength);
	sendCount += strLength;
	// 第一列内容时间
	blueSendBuffer[sendCount++] = 0x2C; // 分隔符
	blueSendBuffer[sendCount++] = 0x31; // 第一列
	blueSendBuffer[sendCount++] = 0x2C; // 分隔符
	strLength = snprintf((char *)str, 199, "%d", test1Set->count + 1);
	memcpy(&blueSendBuffer[sendCount], str, strLength);
	sendCount += strLength;

	// 第二列内容位移
	blueSendBuffer[sendCount++] = 0x2C; // 分隔符
	blueSendBuffer[sendCount++] = 0x32; // 第二列
	blueSendBuffer[sendCount++] = 0x2C; // 分隔符
	strLength = snprintf((char *)str, 199, "%.2f", 1.0 * test1Set->lctArray[test1Set->count]);
	memcpy(&blueSendBuffer[sendCount], str, strLength);
	sendCount += strLength;

	// 第三列内容镍丝
	blueSendBuffer[sendCount++] = 0x2C; // 分隔符
	blueSendBuffer[sendCount++] = 0x33; // 第二列
	blueSendBuffer[sendCount++] = 0x2C; // 分隔符
	strLength = snprintf((char *)str, 199, "%.2f", 1.0 * test1Set->tmptArray[test1Set->count]);
	memcpy(&blueSendBuffer[sendCount], str, strLength);
	sendCount += strLength;

	// 第四列内容气压
	blueSendBuffer[sendCount++] = 0x2C; // 分隔符
	blueSendBuffer[sendCount++] = 0x34; // 第二列
	blueSendBuffer[sendCount++] = 0x2C; // 分隔符
	strLength = snprintf((char *)str, 199, "%.1f", 1.0 * test1Set->airPrsArray[test1Set->count]);
	memcpy(&blueSendBuffer[sendCount], str, strLength);
	sendCount += strLength;
	// 第五列内容气压  防止蓝牙整数bug
	blueSendBuffer[sendCount++] = 0x2C; // 分隔符
	blueSendBuffer[sendCount++] = 0x35; // 第二列
	blueSendBuffer[sendCount++] = 0x2C; // 分隔符
	strLength = snprintf((char *)str, 199, "    ");
	memcpy(&blueSendBuffer[sendCount], str, strLength);
	sendCount += strLength;
	// 第六列内容空格 防止蓝牙整数bug
	blueSendBuffer[sendCount++] = 0x2C; // 分隔符
	blueSendBuffer[sendCount++] = 0x36; // 第二列
	blueSendBuffer[sendCount++] = 0x2C; // 分隔符
	strLength = snprintf((char *)str, 199, "    ");
	memcpy(&blueSendBuffer[sendCount], str, strLength);
	sendCount += strLength;
	// 结束
	blueSendBuffer[sendCount++] = 0x0D; // 结束符
	blueSendBuffer[sendCount++] = 0x0A; //

	ble_msg_send_state = 0;														   // 清除接收标志位
	stm32_to_esp32_data(MiniProgramMsgSend, blueSendBuffer, sendCount, esp32_ble); // 发送标题文字
}

void BlueSendTest1ALL() // 实验1发送全部数据
{
	if (test1Set0.finish == 0)
		BlueTestSendGroup(&test1Set0);
	else
	{
		if (test1Set1.finish == 0)
			BlueTestSendGroup(&test1Set1);
	}
	if (test1Set1.finish == 1)
	{
		if (test1Set2.finish == 0)
			BlueTestSendGroup(&test1Set2);
	}
	if (test1Set2.finish == 1)
	{
		esp32State = ESP32_232_STATE;
		SetSubScreen(3);
	}
}

void BlueSendTestOne(TestSet *testSet)
{
	if (testSet->finish == 0)
		BlueTestSendGroup(testSet);
	else
	{
		if (esp32State == ESP32_BLUE_TEST1_SIMPLE_STATE)
		{
			SetSubScreen(3);
		}
		esp32State = ESP32_232_STATE;
	}
}
void blueSendTmpt() // 蓝牙发送
{
	/* 实验一全部组蓝牙发送 */
	if (esp32State == ESP32_BLUE_SENDTEST1_STATE)
	{
		BlueSendTest1ALL();
	}
	/* 实验一单组实验发送 */
	else if (esp32State == ESP32_BLUE_TEST1_SIMPLE_STATE)
	{
		if (test1Group == 0)
			BlueSendTestOne(&test1Set0);
		else if (test1Group == 1)
			BlueSendTestOne(&test1Set1);
		else if (test1Group == 2)
			BlueSendTestOne(&test1Set2);
	}
}
