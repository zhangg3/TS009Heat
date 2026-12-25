#ifndef _HMI_DRIVER_
#define _HMI_DRIVER_
#include "stdint.h"
#include "usart.h"
#define FIRMWARE_VER 917
#define CRC16_ENABLE 0
#define CRC16_ENABLE_232 0 
#define CMD_MAX_SIZE 64
#define QUEUE_MAX_SIZE 128

#define SD_FILE_EN 0
#define TX_8(P1) SEND_DATA((P1)&0xFF)
#define TX_8N(P,N) SendNU8((uint8 *)P,N)
#define TX_16(P1) TX_8((P1)>>8);TX_8(P1)
#define TX_16N(P,N) SendNU16((uint16 *)P,N)
#define TX_32(P1) TX_16((P1)>>16);TX_16((P1)&0xFFFF)

#define SEND_DATA(P) SendChar(P)
#define BEGIN_CMD() TX_8(0XEE)
#define END_CMD() TX_32(0XFFFCFFFF)

#define uchar    unsigned char
#define uint8    unsigned char
#define uint16   unsigned short int
#define uint32   unsigned long
#define int16    short int
#define int32    long

typedef struct LINE_Float_STRUCT
{

    float QUXIAN_L_UP_X;
    float QUXIAN_L_UP_Y;
    float QUXIAN_R_DOWN_X;
    float QUXIAN_R_DOWN_Y;

    float max_X;
    float max_Y;
    float min_X;
    float min_Y;

    uint16 color; //颜色
}LINE_Float_STRUCT;
uint16 CheckCRC16(uint8 *buffer,uint16 n);
#if FIRMWARE_VER>=908

void SetTextInt32(uint16 screen_id,uint16 control_id,uint32 value,uint8 sign,uint8 fill_zero);
void SetTextFloat(uint16 screen_id,uint16 control_id,float value,uint8 precision,uint8 show_zeros);
void SetTextValue(uint16 screen_id,uint16 control_id,uchar *str);
void SetScreen(uint16 screen_id);
void SetSubScreen(uint16 screen_id);
void Record_Add(uint16 screen_id, uint16 control_id, uint8 *record);
void Record_SetOffset(uint16 screen_id, uint16 control_id, uint16 offset);
void Record_Clear(uint16 screen_id, uint16 control_id);
void Record_Delete(uint16 screen_id, uint16 control_id, uint16 row);
void Write_quxian_Color(uint16 screen_id, uint16 control_id, float *dotx1, float *doty1, uint16 dot_cnt, LINE_Float_STRUCT *p);
void Write_quxian_int16_auto_Color(uint16 screen_id, uint16 control_id, int16_t *dotx1, int16_t *doty1, uint16 dot_cnt, LINE_Float_STRUCT *p);
void SetButtonValue(uint16 screen_id, uint16 control_id, uchar state);
void AnimationPlayFrame(uint16 screen_id, uint16 control_id, uint8 frame_id);
void Clear_quxian(uint16 screen_id, uint16 control_id);
#endif

#endif

