#include "stm32f4xx.h"
#include "beep.h"
#include "delay.h"

/*
 * 蜂鸣器实验: PF8 输出高电平响, 低电平停
 * 现象: 响 200ms, 停 800ms, 循环
 */
int main(void)
{
    delay_init(168);
    BEEP_Init();

    while (1)
    {
        BEEP = 1;      /* 响 */
        delay_ms(200);
        BEEP = 0;      /* 停 */
        delay_ms(800);
    }
}
