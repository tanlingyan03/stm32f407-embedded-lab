#include "stm32f4xx.h"
#include "delay.h"
#include "sys.h"

/*
 * 新建工程模板(ALIENTEK 探索者 STM32F407ZGT6 / 标准外设库 V1.4.0)
 *
 * 1. Keil 工程需添加标准库源文件:
 *    stm32f4xx_rcc.c、stm32f4xx_gpio.c、stm32f4xx_syscfg.c、
 *    stm32f4xx_exti.c、stm32f4xx_misc.c、stm32f4xx_usart.c 等
 * 2. Options -> C/C++ -> Define 填: STM32F40_41xxx, USE_STDPERIPH_DRIVER
 * 3. 时钟由启动文件调用的 SystemInit() 配置:
 *    HSE 8MHz -> PLL_M=8 -> SYSCLK 168MHz, 无需在 main 里重复配置
 */
int main(void)
{
    delay_init(168); /* 系统时钟 168MHz */

    while (1)
    {
        delay_ms(500);
    }
}
