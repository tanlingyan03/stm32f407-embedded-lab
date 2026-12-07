#include "key.h"
#include "delay.h"

/* KEY0~KEY2 上拉输入(按下为低), WK_UP 下拉输入(按下为高) */
void KEY_Init(void)
{
    GPIO_InitTypeDef GPIO_InitStructure;

    RCC_AHB1PeriphClockCmd(RCC_AHB1Periph_GPIOA | RCC_AHB1Periph_GPIOE, ENABLE);

    GPIO_InitStructure.GPIO_Pin  = GPIO_Pin_2 | GPIO_Pin_3 | GPIO_Pin_4;
    GPIO_InitStructure.GPIO_Mode = GPIO_Mode_IN;
    GPIO_InitStructure.GPIO_PuPd = GPIO_PuPd_UP;
    GPIO_Init(GPIOE, &GPIO_InitStructure);

    GPIO_InitStructure.GPIO_Pin  = GPIO_Pin_0;
    GPIO_InitStructure.GPIO_PuPd = GPIO_PuPd_DOWN;
    GPIO_Init(GPIOA, &GPIO_InitStructure);
}

/*
 * 按键扫描
 * mode = 0: 单次模式, 按下后必须松手才能再次触发
 * mode = 1: 连续模式, 按住不放会重复返回键值
 * 返回 0 表示无有效按键, 否则返回 KEYx_PRES / WKUP_PRES
 */
u8 KEY_Scan(u8 mode)
{
    static u8 key_up = 1; /* 松手标志: 1 表示已松手, 允许检测 */

    if (mode)
        key_up = 1; /* 连续模式: 强制允许检测 */

    if (key_up && (KEY0 == 0 || KEY1 == 0 || KEY2 == 0 || WK_UP == 1))
    {
        delay_ms(10); /* 10ms 延时消抖 */
        key_up = 0;

        if (KEY0 == 0)
            return KEY0_PRES;
        else if (KEY1 == 0)
            return KEY1_PRES;
        else if (KEY2 == 0)
            return KEY2_PRES;
        else if (WK_UP == 1)
            return WKUP_PRES;
    }
    else if (KEY0 == 1 && KEY1 == 1 && KEY2 == 1 && WK_UP == 0)
    {
        key_up = 1; /* 全部松手, 重新允许检测 */
    }

    return 0;
}
