#include "Screen.h"
uint8  cmd_buffer[CMD_MAX_SIZE];

void ProcessScreenMessage()
{
		qsize  size = 0;
		size = queue_find_cmd(cmd_buffer,CMD_MAX_SIZE);
		if(size>0&&cmd_buffer[1]!=0x07)
		{
			ProcessMessage((PCTRL_MSG)cmd_buffer, size);
		}
		else if(size>0&&cmd_buffer[1]==0x07)
		{
			__disable_fault_irq();
			NVIC_SystemReset();
		}
}

void ProcessMessage( PCTRL_MSG msg, uint16 size )
{
  uint8 cmd_type = msg->cmd_type;
  uint8 ctrl_msg = msg->ctrl_msg;
  uint8 control_type = msg->control_type;
  uint16 screen_id = PTR2U16(&msg->screen_id);
  uint16 control_id = PTR2U16(&msg->control_id);
  uint32 value = PTR2U32(msg->param);

  switch(cmd_type)
    {
    case NOTIFY_TOUCH_PRESS:
    case NOTIFY_TOUCH_RELEASE:
      NotifyTouchXY(cmd_buffer[1],PTR2U16(cmd_buffer+2),PTR2U16(cmd_buffer+4));
      break;
    case NOTIFY_WRITE_FLASH_OK:
      NotifyWriteFlash(1);
      break;
    case NOTIFY_WRITE_FLASH_FAILD:
      NotifyWriteFlash(0);
      break;
    case NOTIFY_READ_FLASH_OK:
      NotifyReadFlash(1,cmd_buffer+2,size-6);
      break;
    case NOTIFY_READ_FLASH_FAILD:
      NotifyReadFlash(0,0,0);
      break;
    case NOTIFY_READ_RTC:
      NotifyReadRTC(cmd_buffer[2],cmd_buffer[3],cmd_buffer[4],cmd_buffer[5],cmd_buffer[6],cmd_buffer[7],cmd_buffer[8]);
      break;
    case NOTIFY_CONTROL:
    {
      if(ctrl_msg==MSG_GET_CURRENT_SCREEN)
      {
          NotifyScreen(screen_id);
        }
      else
        {
          switch(control_type)
            {
            case kCtrlButton:
              NotifyButton(screen_id,control_id,msg->param[1]);
              break;
            case kCtrlText:
              NotifyText(screen_id,control_id,msg->param);
              break;
            case kCtrlProgress:
              NotifyProgress(screen_id,control_id,value);
              break;
            case kCtrlSlider:
              NotifySlider(screen_id,control_id,value);
              break;
            case kCtrlMeter:
              NotifyMeter(screen_id,control_id,value);
              break;
            case kCtrlMenu:
              NotifyMenu(screen_id,control_id,msg->param[0],msg->param[1]);
              break;
            case kCtrlSelector:
              NotifySelector(screen_id,control_id,msg->param[0]);
              break;
            case  kCtrlDropList:
              NotifySelector(screen_id,control_id,value);
              break;
            case kCtrlRTC:
              NotifyTimer(screen_id,control_id);
              break;
            default:
              break;
            }
        }
      break;
			}
    default:
      break;
    }
}



