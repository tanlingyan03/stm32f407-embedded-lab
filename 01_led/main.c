#include "stm32f4xx.h"
#include "led.h"
#include "delay.h"

/*
 * 跑马灯: 三种点灯写法依次演示
 *
 * 写法一  库函数 GPIO_SetBits / GPIO_ResetBits
 *         可读性最好, 但本质是函数调用, 有调用/返回开销。
 * 写法二  直接写 BSRRH / BSRRL 寄存器
 *         BSRRL 低 16 位写 1 置高, BSRRH 高 16 位写 1 拉低;
 *         一次写操作完成, 不需要读-改-写, 速度快, 可读性差。
 * 写法三  位带操作 LED0 = 1
 *         把 ODR 的 1 个 bit 映射到别名区 1 个字, 像 51 一样给单 bit 赋值;
 *         编译器生成单条存储指令, 也是原子操作, 写法最接近传统 MCU。
 *
 * 三种写法最终都是修改 GPIOF->ODR, 效果完全相同, 区别只在代码风格与开销。
 * LED0 = PF9, LED1 = PF10, 低电平点亮。
 */
int main(void)
{
    delay_init(168); /* 168MHz */
    LED_Init();

    while (1)
    {
        /* 写法一: 库函数 */
        GPIO_ResetBits(GPIOF, GPIO_Pin_9); /* PF9 低 -> LED0 亮 */
        GPIO_SetBits(GPIOF, GPIO_Pin_10);  /* PF10 高 -> LED1 灭 */
        delay_ms(300);

        GPIO_SetBits(GPIOF, GPIO_Pin_9);   /* LED0 灭 */
        GPIO_ResetBits(GPIOF, GPIO_Pin_10);/* LED1 亮 */
        delay_ms(300);

        /* 写法二: BSRR 寄存器, 低 16 位置高, 高 16 位拉低 */
        GPIOF->BSRRH = GPIO_Pin_9;  /* PF9 = 0, LED0 亮 */
        GPIOF->BSRRL = GPIO_Pin_10; /* PF10 = 1, LED1 灭 */
        delay_ms(300);

        GPIOF->BSRRL = GPIO_Pin_9;  /* LED0 灭 */
        GPIOF->BSRRH = GPIO_Pin_10; /* LED1 亮 */
        delay_ms(300);

        /* 写法三: 位带操作 */
        LED0 = 0; /* PF9 输出低 */
        LED1 = 1;
        delay_ms(300);

        LED0 = 1;
        LED1 = 0;
        delay_ms(300);
    }
}
