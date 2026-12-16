#include "calibration.h"

xCalib xAirPrs =
	{
		.coeff = 107.12035,
		.zero = -18.51430,
};

void CalibrationPara(xCalib *p)
{
	p->coeff = (p->y2 - p->y1) / ((p->x2 - p->x1));
	p->zero = (p->y1 - p->coeff * p->x1);
}
