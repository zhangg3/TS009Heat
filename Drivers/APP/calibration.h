#ifndef APP_CALIBRATION_H_
#define APP_CALIBRATION_H_

typedef struct xCalib
{
	float value ;//ֵ
	float x1;
	float x2;
	float y1;
	float y2;
	float coeff;
	float zero;
}xCalib;
extern xCalib xAirPrs;

void CalibrationPara(xCalib *p);


#endif /* APP_CALIBRATION_H_ */
