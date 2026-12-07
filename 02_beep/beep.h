#ifndef __BEEP_H
#define __BEEP_H

#include "sys.h"

/* 蜂鸣器 = PF8, 高电平响 */
#define BEEP PFout(8)

void BEEP_Init(void);

#endif
