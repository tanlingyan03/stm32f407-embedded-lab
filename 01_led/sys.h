#ifndef __SYS_H
#define __SYS_H

#include "stm32f4xx.h"

/* 基础类型, 标准库未提供, 与 ALIENTEK 例程保持一致 */
typedef unsigned char  u8;
typedef unsigned short u16;
typedef unsigned int   u32;

/* ---------------- 位带操作 ----------------
 * STM32F4 外设区 0x40000000 ~ 0x400FFFFF 支持位带,
 * 映射到别名区 0x42000000 ~ 0x43FFFFFF, 每个 bit 占一个 32 位字。
 * 别名地址 = (寄存器地址 & 0xF0000000) + 0x02000000
 *          + ((寄存器地址 & 0x000FFFFF) << 5) + (bit号 << 2)
 */
#define BITBAND(addr, bitnum)  ((addr & 0xF0000000) + 0x02000000 + ((addr & 0x000FFFFF) << 5) + (bitnum << 2))
#define MEM_ADDR(addr)         *((volatile unsigned long *)(addr))
#define BIT_ADDR(addr, bitnum) MEM_ADDR(BITBAND(addr, bitnum))

/* GPIO 输出寄存器 ODR 偏移 0x14, 输入寄存器 IDR 偏移 0x10 */
#define GPIOA_ODR_Addr (GPIOA_BASE + 0x14)
#define GPIOB_ODR_Addr (GPIOB_BASE + 0x14)
#define GPIOC_ODR_Addr (GPIOC_BASE + 0x14)
#define GPIOD_ODR_Addr (GPIOD_BASE + 0x14)
#define GPIOE_ODR_Addr (GPIOE_BASE + 0x14)
#define GPIOF_ODR_Addr (GPIOF_BASE + 0x14)
#define GPIOG_ODR_Addr (GPIOG_BASE + 0x14)
#define GPIOH_ODR_Addr (GPIOH_BASE + 0x14)
#define GPIOI_ODR_Addr (GPIOI_BASE + 0x14)

#define GPIOA_IDR_Addr (GPIOA_BASE + 0x10)
#define GPIOB_IDR_Addr (GPIOB_BASE + 0x10)
#define GPIOC_IDR_Addr (GPIOC_BASE + 0x10)
#define GPIOD_IDR_Addr (GPIOD_BASE + 0x10)
#define GPIOE_IDR_Addr (GPIOE_BASE + 0x10)
#define GPIOF_IDR_Addr (GPIOF_BASE + 0x10)
#define GPIOG_IDR_Addr (GPIOG_BASE + 0x10)
#define GPIOH_IDR_Addr (GPIOH_BASE + 0x10)
#define GPIOI_IDR_Addr (GPIOI_BASE + 0x10)

/* 端口输出: PAout(0) = 1 即 PA0 输出高电平 */
#define PAout(n) BIT_ADDR(GPIOA_ODR_Addr, n)
#define PBout(n) BIT_ADDR(GPIOB_ODR_Addr, n)
#define PCout(n) BIT_ADDR(GPIOC_ODR_Addr, n)
#define PDout(n) BIT_ADDR(GPIOD_ODR_Addr, n)
#define PEout(n) BIT_ADDR(GPIOE_ODR_Addr, n)
#define PFout(n) BIT_ADDR(GPIOF_ODR_Addr, n)
#define PGout(n) BIT_ADDR(GPIOG_ODR_Addr, n)
#define PHout(n) BIT_ADDR(GPIOH_ODR_Addr, n)
#define PIout(n) BIT_ADDR(GPIOI_ODR_Addr, n)

/* 端口输入 */
#define PAin(n) BIT_ADDR(GPIOA_IDR_Addr, n)
#define PBin(n) BIT_ADDR(GPIOB_IDR_Addr, n)
#define PCin(n) BIT_ADDR(GPIOC_IDR_Addr, n)
#define PDin(n) BIT_ADDR(GPIOD_IDR_Addr, n)
#define PEin(n) BIT_ADDR(GPIOE_IDR_Addr, n)
#define PFin(n) BIT_ADDR(GPIOF_IDR_Addr, n)
#define PGin(n) BIT_ADDR(GPIOG_IDR_Addr, n)
#define PHin(n) BIT_ADDR(GPIOH_IDR_Addr, n)
#define PIin(n) BIT_ADDR(GPIOI_IDR_Addr, n)

#endif
