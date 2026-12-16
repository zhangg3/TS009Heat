#ifndef __BLUEDATASEND_H
#define __BLUEDATASEND_H

#include "stdint.h"
typedef struct TestSet
{
    uint8_t sendTitleFinish; // 是否发送标题成功
    uint8_t haveSendTitleOnce; // 是否发送过标题
	float *lctArray;//数据数组
	float *tmptArray;//数据数组
	float *airPrsArray;//数据数组
	int16_t *itvTime;//采样间隔
	int16_t *finalCount;//数据个数
	uint16_t count;//已发送个数
	uint8_t firstSendZero; //第一次发送是否发送了count为0的数据
	void (*sendPacket)(struct TestSet* );//发送数据函数指针
    void (*sendTitle)(void);//发送标题函数指针
    uint8_t finish; // 完成
} TestSet;


extern int PVRow,dataRow;
extern TestSet test1Set0 ;
extern TestSet test1Set1 ;
extern TestSet test1Set2 ;
void blueSendTitleTmpt();
void blueSendDataTmpt();
void blueSendTmpt();
void Test2SendPacket(TestSet *test2Set);
void Test1SendPacket(TestSet *test1Set);
uint8_t  BlueTestSendGroup(TestSet *testSet);//发送数组
void Test1InitALL();
void blueSendTest1Title();
#endif
