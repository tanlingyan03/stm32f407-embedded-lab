#ifndef __KEY_H
#define __KEY_H

#include "sys.h"

/* 按键引脚: KEY0=PE4, KEY1=PE3, KEY2=PE2 按下为低; WK_UP=PA0 按下为高 */
#define KEY0   PEin(4)
#define KEY1   PEin(3)
#define KEY2   PEin(2)
#define WK_UP  PAin(0)

/* KEY_Scan 返回值 */
#define KEY0_PRES 1
#define KEY1_PRES 2
#define KEY2_PRES 3
#define WKUP_PRES 4

void KEY_Init(void);
u8 KEY_Scan(u8 mode); /* mode: 0 单次按下只返回一次, 1 连续检测 */

#endif
