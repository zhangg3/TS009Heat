#ifndef __STMFLASH_H
#define __STMFLASH_H

#define STM32_FLASH_SIZE        0x40000
#define STM32_FLASH_BASE        0x08000000


#if STM32_FLASH_SIZE < 256 * 1024
#define STM32_SECTOR_SIZE   1024
#else
#define STM32_SECTOR_SIZE   2048
#endif


#define STM32_FLASH_KEY1        0X45670123
#define STM32_FLASH_KEY2        0XCDEF89AB
#include "stdint.h"


uint16_t stmflash_read_halfword(uint32_t faddr);
void stmflash_read(uint32_t raddr, uint16_t *pbuf, uint16_t length);
void stmflash_write(uint32_t waddr, uint16_t *pbuf, uint16_t length);


void test_write(uint32_t waddr, uint16_t wdata);

#endif


















