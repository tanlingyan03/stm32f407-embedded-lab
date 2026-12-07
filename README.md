# STM32F407 系统结构与接口技术 · 外设实验

基于 ALIENTEK 探索者 STM32F407ZGT6 开发板，C 语言 + 标准外设库 V1.4.0，Keil MDK5 开发。

![开发板](docs/images/led.jpg)

## 环境

| 项目 | 说明 |
| --- | --- |
| 开发板 | ALIENTEK 探索者 STM32F407ZGT6 |
| 系统时钟 | 168 MHz（HSE 8MHz 晶振，PLL_M = 8） |
| IDE | Keil MDK5 |
| 固件库 | STM32F4xx StdPeriph V1.4.0 |

每个实验目录都是独立的，包含 `main.c`、对应驱动、`delay.c/h`、`sys.h`，可直接把目录内容加入自己新建的 Keil 工程。

## 实验清单

| 序号 | 实验 | 引脚 | 要点 |
| --- | --- | --- | --- |
| 00 | 新建工程模板 | — | 从零搭建 MDK5 工程 |
| 01 | 跑马灯 | PF9、PF10 | 库函数 / BSRR 寄存器 / 位带 三种写法 |
| 02 | 蜂鸣器 | PF8 | GPIO 推挽输出，高电平响 |
| 03 | 按键输入 | PE2/3/4、PA0 | 10ms 消抖，单次 / 连续两种扫描模式 |
| 04 | 外部中断 | PE2/3/4、PA0 | EXTI + NVIC 优先级、清挂起位 |

## 引脚约定

| 外设 | 引脚 | 有效电平 |
| --- | --- | --- |
| LED0 | PF9 | 低电平点亮 |
| LED1 | PF10 | 低电平点亮 |
| BEEP | PF8 | 高电平响 |
| KEY0 | PE4 | 按下为低 |
| KEY1 | PE3 | 按下为低 |
| KEY2 | PE2 | 按下为低 |
| WK_UP | PA0 | 按下为高 |

## 编译烧录

Keil 打开自己建立的 `.uvprojx` → F7 编译 → Download → 复位。

注意 `Options → C/C++ → Define` 需包含 `STM32F40_41xxx, USE_STDPERIPH_DRIVER`。

## 踩坑记录

- 按键一次按下触发多次：机械抖动，加延时确认 + 松手检测
- 串口/时钟相关：HSE 与 PLL_M 要和 8MHz 晶振匹配
- 中断只进一次：ISR 末尾漏了 `EXTI_ClearITPendingBit()`
- 中断不进：函数名必须与启动文件向量表完全一致

## 已知不足

- 中断中用延时消抖（阻塞），应改为定时器扫描
- 未使用 DMA，串口未做环形缓冲
- 仅板级现象验证，无单元测试
