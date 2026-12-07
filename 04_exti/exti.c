#include "exti.h"
#include "led.h"
#include "key.h"
#include "delay.h"

/*
 * 外部中断配置
 * KEY0  PE4 -> EXTI4 -> EXTI4_IRQn  抢占 0, 子优先级 2  下降沿
 * KEY1  PE3 -> EXTI3 -> EXTI3_IRQn  抢占 2, 子优先级 2  下降沿
 * KEY2  PE2 -> EXTI2 -> EXTI2_IRQn  抢占 3, 子优先级 3  下降沿
 * WK_UP PA0 -> EXTI0 -> EXTI0_IRQn  抢占 0, 子优先级 3  上升沿
 * 注意: F4 的引脚中断映射由 SYSCFG 完成(不是 F1 的 AFIO), 需先开 SYSCFG 时钟
 */
void EXTIX_Init(void)
{
    EXTI_InitTypeDef EXTI_InitStructure;
    NVIC_InitTypeDef NVIC_InitStructure;

    KEY_Init(); /* 按键引脚配置为输入 */

    RCC_APB2PeriphClockCmd(RCC_APB2Periph_SYSCFG, ENABLE);
    NVIC_PriorityGroupConfig(NVIC_PriorityGroup_2); /* 2 位抢占 + 2 位子优先级 */

    /* ---- EXTI4: KEY0 (PE4) ---- */
    SYSCFG_EXTILineConfig(EXTI_PortSourceGPIOE, EXTI_PinSource4);

    EXTI_InitStructure.EXTI_Line    = EXTI_Line4;
    EXTI_InitStructure.EXTI_Mode    = EXTI_Mode_Interrupt;
    EXTI_InitStructure.EXTI_Trigger = EXTI_Trigger_Falling;
    EXTI_InitStructure.EXTI_LineCmd = ENABLE;
    EXTI_Init(&EXTI_InitStructure);

    NVIC_InitStructure.NVIC_IRQChannel                   = EXTI4_IRQn;
    NVIC_InitStructure.NVIC_IRQChannelPreemptionPriority = 0;
    NVIC_InitStructure.NVIC_IRQChannelSubPriority        = 2;
    NVIC_InitStructure.NVIC_IRQChannelCmd                = ENABLE;
    NVIC_Init(&NVIC_InitStructure);

    /* ---- EXTI3: KEY1 (PE3) ---- */
    SYSCFG_EXTILineConfig(EXTI_PortSourceGPIOE, EXTI_PinSource3);

    EXTI_InitStructure.EXTI_Line    = EXTI_Line3;
    EXTI_InitStructure.EXTI_Trigger = EXTI_Trigger_Falling;
    EXTI_Init(&EXTI_InitStructure);

    NVIC_InitStructure.NVIC_IRQChannel                   = EXTI3_IRQn;
    NVIC_InitStructure.NVIC_IRQChannelPreemptionPriority = 2;
    NVIC_InitStructure.NVIC_IRQChannelSubPriority        = 2;
    NVIC_Init(&NVIC_InitStructure);

    /* ---- EXTI2: KEY2 (PE2) ---- */
    SYSCFG_EXTILineConfig(EXTI_PortSourceGPIOE, EXTI_PinSource2);

    EXTI_InitStructure.EXTI_Line    = EXTI_Line2;
    EXTI_InitStructure.EXTI_Trigger = EXTI_Trigger_Falling;
    EXTI_Init(&EXTI_InitStructure);

    NVIC_InitStructure.NVIC_IRQChannel                   = EXTI2_IRQn;
    NVIC_InitStructure.NVIC_IRQChannelPreemptionPriority = 3;
    NVIC_InitStructure.NVIC_IRQChannelSubPriority        = 3;
    NVIC_Init(&NVIC_InitStructure);

    /* ---- EXTI0: WK_UP (PA0) ---- */
    SYSCFG_EXTILineConfig(EXTI_PortSourceGPIOA, EXTI_PinSource0);

    EXTI_InitStructure.EXTI_Line    = EXTI_Line0;
    EXTI_InitStructure.EXTI_Trigger = EXTI_Trigger_Rising;
    EXTI_Init(&EXTI_InitStructure);

    NVIC_InitStructure.NVIC_IRQChannel                   = EXTI0_IRQn;
    NVIC_InitStructure.NVIC_IRQChannelPreemptionPriority = 0;
    NVIC_InitStructure.NVIC_IRQChannelSubPriority        = 3;
    NVIC_Init(&NVIC_InitStructure);
}

/* KEY0 按下: 翻转 LED0 */
void EXTI4_IRQHandler(void)
{
    delay_ms(10); /* 简单消抖(阻塞方式, 仅演示用) */
    if (KEY0 == 0)
        LED0 = !LED0;

    EXTI_ClearITPendingBit(EXTI_Line4); /* 必须清挂起标志, 否则反复进中断 */
}

/* KEY1 按下: 翻转 LED1 */
void EXTI3_IRQHandler(void)
{
    delay_ms(10);
    if (KEY1 == 0)
        LED1 = !LED1;

    EXTI_ClearITPendingBit(EXTI_Line3);
}

/* KEY2 按下: 同时翻转 LED0 / LED1 */
void EXTI2_IRQHandler(void)
{
    delay_ms(10);
    if (KEY2 == 0)
    {
        LED0 = !LED0;
        LED1 = !LED1;
    }

    EXTI_ClearITPendingBit(EXTI_Line2);
}

/* WK_UP 按下: 两灯全亮 */
void EXTI0_IRQHandler(void)
{
    delay_ms(10);
    if (WK_UP == 1)
    {
        LED0 = 0;
        LED1 = 0;
    }

    EXTI_ClearITPendingBit(EXTI_Line0);
}
