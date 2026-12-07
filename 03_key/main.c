#include "stm32f4xx.h"
#include "led.h"
#include "key.h"
#include "delay.h"

/*
 * 按键输入实验(轮询方式)
 * KEY0 -> 翻转 LED0
 * KEY1 -> 翻转 LED1
 * KEY2 -> 同时翻转 LED0 / LED1
 * WK_UP-> 两灯全亮
 * KEY_Scan(0) 为单次模式; 改成 KEY_Scan(1) 即按住连续触发
 */
int main(void)
{
    u8 key;

    delay_init(168);
    LED_Init();
    KEY_Init();

    LED0 = 1; /* 上电全灭 */
    LED1 = 1;

    while (1)
    {
        key = KEY_Scan(0);

        switch (key)
        {
            case KEY0_PRES:
                LED0 = !LED0;
                break;
            case KEY1_PRES:
                LED1 = !LED1;
                break;
            case KEY2_PRES:
                LED0 = !LED0;
                LED1 = !LED1;
                break;
            case WKUP_PRES:
                LED0 = 0;
                LED1 = 0;
                break;
            default:
                delay_ms(10);
                break;
        }
    }
}
