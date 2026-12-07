#include "stm32f4xx.h"
#include "led.h"
#include "exti.h"
#include "delay.h"

/*
 * 外部中断实验
 * KEY0 / KEY1 / KEY2 下降沿, WK_UP 上升沿, 具体优先级见 exti.c
 * 现象由中断服务函数直接操作 LED, 主循环不需要干预
 */
int main(void)
{
    delay_init(168);
    LED_Init();
    EXTIX_Init(); /* 内部会调用 KEY_Init 配置引脚 */

    LED0 = 1; /* 上电全灭 */
    LED1 = 1;

    while (1)
    {
        delay_ms(500); /* 中断方式, 主循环空转 */
    }
}
