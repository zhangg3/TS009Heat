#ifndef __SCREEN_H
#define __SCREEN_H
#include "hmi_driver.h"
#include "cmd_process.h"
#include "stdlib.h"
#include "string.h"
#include "cmd_queue.h"
#include "ScreenHeader.h"
extern uint8  cmd_buffer[CMD_MAX_SIZE];
void ProcessScreenMessage();
#endif
