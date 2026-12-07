#include "delay.h"

static u32 fac_us = 0; /* 1us 对应的 SysTick 计数个数 */

/* SysTick 时钟 = HCLK/8, 168MHz 时 1us 计数 21 次 */
void delay_init(u8 SYSCLK)
{
    SysTick_CLKSourceConfig(SysTick_CLKSource_HCLK_Div8);
    fac_us = SYSCLK / 8;

    SysTick->LOAD = 0xFFFFFF;                 /* 24 位计数器, 自由运行 */
    SysTick->VAL  = 0;                        /* 清空当前计数 */
    SysTick->CTRL |= SysTick_CTRL_ENABLE_Msk; /* 启动计数, 不开启中断 */
}

void delay_us(u32 nus)
{
    u32 ticks  = nus * fac_us; /* 需要等待的计数个数 */
    u32 reload = SysTick->LOAD;
    u32 told   = SysTick->VAL;
    u32 tnow, tcnt = 0;

    while (tcnt < ticks)
    {
        tnow = SysTick->VAL;
        if (tnow != told)
        {
            if (tnow < told)
                tcnt += told - tnow; /* 正常倒计数 */
            else
                tcnt += reload - tnow + told; /* 计数器已回绕 */
            told = tnow;
        }
    }
}

void delay_ms(u32 nms)
{
    while (nms--)
        delay_us(1000);
}
