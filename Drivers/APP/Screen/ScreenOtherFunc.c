#include "Screen.h"
#include "TS009_Exeperiment.h"
uint16 currentScreen, lastScreen = StartupID;
void NotifyScreen(uint16 screen_id)
{
  if (currentScreen == DataCurveID || currentScreen == 14 || currentScreen == StartupID)
    lastScreen = currentScreen;
  currentScreen = screen_id;
}

void NotifyTouchXY(uint8 press, uint16 x, uint16 y)
{
}

void NotifyProgress(uint16 screen_id, uint16 control_id, uint32 value)
{
}

void NotifySlider(uint16 screen_id, uint16 control_id, uint32 value)
{
}

void NotifyMeter(uint16 screen_id, uint16 control_id, uint32 value)
{
}

void NotifyMenu(uint16 screen_id, uint16 control_id, uint8 item, uint8 state)
{
  TS009Exp_NotifyMenu(screen_id,control_id,item,state);
}

void NotifySelector(uint16 screen_id, uint16 control_id, uint8 item)
{
}

void NotifyTimer(uint16 screen_id, uint16 control_id)
{
}

void NotifyReadFlash(uint8 status, uint8 *_data, uint16 length)
{
}

void NotifyWriteFlash(uint8 status)
{
}

void NotifyReadRTC(uint8 year, uint8 month, uint8 week, uint8 day, uint8 hour, uint8 minute, uint8 second)
{
}
