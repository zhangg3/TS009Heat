#include "hmi_driver.h"

#if (CRC16_ENABLE)

static uint16_t _crc16 = 0xffff;

static void AddCRC16(uint8 *buffer, uint16 n, uint16 *pcrc)
{
    uint16 i, j, carry_flag, a;

    for (i = 0; i < n; i++)
    {
        *pcrc = *pcrc ^ buffer[i];
        for (j = 0; j < 8; j++)
        {
            a = *pcrc;
            carry_flag = a & 0x0001;
            *pcrc = *pcrc >> 1;
            if (carry_flag == 1)
                *pcrc = *pcrc ^ 0xa001;
        }
    }
}

uint16 CheckCRC16(uint8 *buffer, uint16 n)
{
    uint16 crc0 = 0x0;
    uint16 crc1 = 0xffff;

    if (n >= 2)
    {
        crc0 = ((buffer[n - 2] << 8) | buffer[n - 1]);
        AddCRC16(buffer, n - 2, &crc1);
    }

    return (crc0 == crc1);
}

void SEND_DATA(uint8 c)
{
    AddCRC16(&c, 1, &_crc16);
    SendChar(c);
}

void BEGIN_CMD()
{
    TX_8(0XEE);
    _crc16 = 0XFFFF;
}

void END_CMD()
{
    uint16 crc16 = _crc16;
    TX_16(crc16);
    TX_32(0XFFFCFFFF);
}

#else

#endif

void DelayMS(unsigned int n)
{
    int i, j;
    for (i = n; i > 0; i--)
        for (j = 1000; j > 0; j--)
            ;
}

void SendStrings(uchar *str)
{
    while (*str)
    {
        TX_8(*str);
        str++;
    }
}

void SendNU8(uint8 *pData, uint16 nDataLen)
{
    uint16 i = 0;
    for (; i < nDataLen; ++i)
    {
        TX_8(pData[i]);
    }
}

void SendNU16(uint16 *pData, uint16 nDataLen)
{
    uint16 i = 0;
    for (; i < nDataLen; ++i)
    {
        TX_16(pData[i]);
    }
}
#if FIRMWARE_VER >= 908

void SetTextInt32(uint16 screen_id, uint16 control_id, uint32 value, uint8 sign, uint8 fill_zero)
{
    BEGIN_CMD();
    TX_8(0xB1);
    TX_8(0x07);
    TX_16(screen_id);
    TX_16(control_id);
    TX_8(sign ? 0X01 : 0X00);
    TX_8((fill_zero & 0x0f) | 0x80);
    TX_32(value);
    END_CMD();
}

void SetTextFloat(uint16 screen_id, uint16 control_id, float value, uint8 precision, uint8 show_zeros)
{
    uint8 i = 0;

    BEGIN_CMD();
    TX_8(0xB1);
    TX_8(0x07);
    TX_16(screen_id);
    TX_16(control_id);
    TX_8(0x02);
    TX_8((precision & 0x0f) | (show_zeros ? 0x80 : 0x00));

    for (i = 0; i < 4; ++i)
    {
#if (0)
        TX_8(((uint8 *)&value)[i]);
#else
        TX_8(((uint8 *)&value)[3 - i]);
#endif
    }
    END_CMD();
}
#endif
void SetTextValue(uint16 screen_id, uint16 control_id, uchar *str)
{
    BEGIN_CMD();
    TX_8(0xB1);
    TX_8(0x10);
    TX_16(screen_id);
    TX_16(control_id);
    SendStrings(str);
    END_CMD();
}
void SetScreen(uint16 screen_id)
{
    BEGIN_CMD();
    TX_8(0xB1);
    TX_8(0x00);
    TX_16(screen_id);
    END_CMD();
}
void SetSubScreen(uint16 screen_id)
{
    BEGIN_CMD();
    TX_8(0xB1);
    TX_8(0x0A);
    TX_16(screen_id);
    END_CMD();
}
/*!
 *  \brief
 *  \param  screen_id 画面ID
 *  \param  control_id 控件iD
 *  \param  record 记录
 */
void Record_Add(uint16 screen_id, uint16 control_id, uint8 *record)
{
    BEGIN_CMD();
    TX_8(0xB1);
    TX_8(0x52);
    TX_16(screen_id);
    TX_16(control_id);

    SendStrings(record);

    END_CMD();
}

void Record_SetOffset(uint16 screen_id, uint16 control_id, uint16 offset)
{
    BEGIN_CMD();
    TX_8(0xB1);
    TX_8(0x54);
    TX_16(screen_id);
    TX_16(control_id);
    TX_16(offset);
    END_CMD();
}
void Record_Clear(uint16 screen_id, uint16 control_id)
{
    BEGIN_CMD();
    TX_8(0xB1);
    TX_8(0x53);
    TX_16(screen_id);
    TX_16(control_id);
    END_CMD();
}
void Record_Delete(uint16 screen_id, uint16 control_id, uint16 row)
{
    BEGIN_CMD();
    TX_8(0xB1);
    TX_8(0x58);
    TX_16(screen_id);
    TX_16(control_id);

    TX_16(row);

    END_CMD();
}
/*!
 *  \brief    播放定制帧
 *  \param  screen_id 画面id
 *  \param  control_id 控件ID
 *  \param  frame_id 帧ID
 */
void AnimationPlayFrame(uint16 screen_id, uint16 control_id, uint8 frame_id)
{
    BEGIN_CMD();
    TX_8(0xB1);
    TX_8(0x23);
    TX_16(screen_id);
    TX_16(control_id);
    TX_8(frame_id);
    END_CMD();
}
void Clear_quxian(uint16 screen_id, uint16 control_id)
{
    BEGIN_CMD();
    TX_8(0xB1);
    TX_8(0x10);
    TX_16(screen_id);
    TX_16(control_id);
    END_CMD();
}
void Write_quxian_Color(uint16 screen_id, uint16 control_id,
                        float *dotx1, float *doty1, uint16 dot_cnt, struct LINE_Float_STRUCT *p) // 注意dot_cnt为实际个数，而数组从0开始
{
    uint16 index, step;
    float xPoint, yPoint;
    float xRange, xDataRange, yRange, yDataRange;
    float xMax, xMin, yMax, yMin;
    uint16 pointCount;
    float xPoints[105], yPoints[105];
    uint16 xyPoints[210]; // combined array

    if (dot_cnt == 0)
        return;

    if (dot_cnt > 0)
    {
        step = dot_cnt / 100 + 1;
        index = 0;
        while ((index * step) < dot_cnt)
        {
            xPoints[index] = dotx1[index * step];
            yPoints[index] = doty1[index * step]; // curve cannot display negative part, shift up by 10000 to show negative numbers
            index++;
        }

        pointCount = index - 1;

        xMax = xPoints[0];
        xMin = xPoints[0];
        yMax = yPoints[0];
        yMin = yPoints[0];

        for (index = 0; index <= pointCount; index++)
        {
            if (xMax < xPoints[index])
                xMax = xPoints[index];
            if (xMin > xPoints[index])
                xMin = xPoints[index];
            if (yMax < yPoints[index])
                yMax = yPoints[index];
            if (yMin > yPoints[index])
                yMin = yPoints[index];
        }
        p->max_X = xMax;
        p->min_X = xMin;
        p->max_Y = yMax;
        p->min_Y = yMin;

        xRange = p->QUXIAN_R_DOWN_X - p->QUXIAN_L_UP_X;
        xDataRange = xMax - xMin;
        yRange = p->QUXIAN_R_DOWN_Y - p->QUXIAN_L_UP_Y;
        yDataRange = yMax - yMin;

        for (index = 0; index <= pointCount; index++)
        {
            xPoint = 1.0 * xRange * (xPoints[index] - xMin) / (xDataRange) + p->QUXIAN_L_UP_X;
            yPoint = p->QUXIAN_R_DOWN_Y - 1.0 * (yRange * (yPoints[index] - yMin) / (yDataRange));

            if (yPoint < p->QUXIAN_L_UP_Y)
                yPoint = p->QUXIAN_L_UP_Y;

            xyPoints[2 * index] = (uint16)xPoint;
            xyPoints[2 * index + 1] = (uint16)yPoint;
        }

        BEGIN_CMD();
        TX_8(0xB1);
        TX_8(0x10);
        TX_16(screen_id);
        TX_16(control_id);
        TX_8(0x02);
        TX_16(p->color);
        TX_16N(xyPoints, (pointCount + 1) * 2);
        END_CMD();
    }
}

void Write_quxian_int16_auto_Color(uint16 screen_id, uint16 control_id,
                                   int16_t *dotx1, int16_t *doty1,
                                   uint16 dot_cnt, struct LINE_Float_STRUCT *p) // 注意dot_cnt为实际个数，而数组从0开始
{
    uint16 index, step;
    float xPoint, yPoint;
    float xRange, xDataRange, yRange, yDataRange;
    float xMax, xMin, yMax, yMin;
    uint16 pointCount;
    float xPoints[105], yPoints[105];
    uint16 xyPoints[210]; // combined array

    if (dot_cnt == 0)
        return;

    if (dot_cnt > 0)
    {
        step = dot_cnt / 100 + 1;
        index = 0;
        while ((index * step) < dot_cnt)
        {
            xPoints[index] = dotx1[index * step];
            yPoints[index] = doty1[index * step]; // curve cannot display negative part, shift up by 10000 to show negative numbers
            index++;
        }

        pointCount = index - 1;

        xMax = xPoints[0] + 0.01;
        xMin = xPoints[0];
        yMax = yPoints[0] + 0.01;
        yMin = yPoints[0];

        for (index = 0; index <= pointCount; index++)
        {
            if (xMax < xPoints[index])
                xMax = xPoints[index];
            if (xMin > xPoints[index])
                xMin = xPoints[index];
            if (yMax < yPoints[index])
                yMax = yPoints[index];
            if (yMin > yPoints[index])
                yMin = yPoints[index];
        }
        p->max_X = xMax;
        p->min_X = xMin;
        p->max_Y = yMax;
        p->min_Y = yMin;

        xRange = p->QUXIAN_R_DOWN_X - p->QUXIAN_L_UP_X;
        xDataRange = xMax - xMin;
        yRange = p->QUXIAN_R_DOWN_Y - p->QUXIAN_L_UP_Y;
        yDataRange = yMax - yMin;

        for (index = 0; index <= pointCount; index++)
        {
            xPoint = 1.0 * xRange * (xPoints[index] - xMin) / (xDataRange) + p->QUXIAN_L_UP_X;
            yPoint = p->QUXIAN_R_DOWN_Y - 1.0 * (yRange * (yPoints[index] - yMin) / (yDataRange));

            if (yPoint < p->QUXIAN_L_UP_Y)
                yPoint = p->QUXIAN_L_UP_Y;

            xyPoints[2 * index] = (uint16)xPoint;
            xyPoints[2 * index + 1] = (uint16)yPoint;
        }

        BEGIN_CMD();
        TX_8(0xB1);
        TX_8(0x10);
        TX_16(screen_id);
        TX_16(control_id);
        TX_8(0x02);
        TX_16(p->color);
        TX_16N(xyPoints, (pointCount + 1) * 2);
        END_CMD();
    }
}

/*!
 *  \brief    设置按钮状态
 *  \param  screen_id 屏幕ID
 *  \param  control_id 控件ID
 *  \param  value 按钮状态
 */
void SetButtonValue(uint16 screen_id, uint16 control_id, uchar state)
{
    BEGIN_CMD();
    TX_8(0xB1);
    TX_8(0x10);
    TX_16(screen_id);
    TX_16(control_id);
    TX_8(state);
    END_CMD();
}