#ifndef __DELAY_H
#define __DELAY_H

#include "sys.h"

void delay_init(u8 SYSCLK); /* 系统时钟, 单位 MHz, F407 填 168 */
void delay_us(u32 nus);
void delay_ms(u32 nms);

#endif
