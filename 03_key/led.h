#ifndef __LED_H
#define __LED_H

#include "sys.h"

/* LED0 = PF9, LED1 = PF10, 低电平点亮 */
#define LED0 PFout(9)
#define LED1 PFout(10)

void LED_Init(void);

#endif
