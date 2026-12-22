#ifndef REG_H
#define REG_H
#include <stdint.h>
typedef uint32_t u32;

#define RCC_BASE 0x40023800
typedef struct
{
    u32 CR;
    u32 PLLCFGR;
    u32 CFGR;
    u32 reserved[9];
    u32 AHB1ENR;
    u32 AHB2ENR;
    u32 AHB3ENR;
    u32 reserved1;
    u32 APB1ENR;
    u32 APB2ENR;
} RCC_Type;
#define RCC ((RCC_Type *)RCC_BASE)

#define GPIOA_BASE 0x40020000
#define GPIOB_BASE 0x40020400
typedef struct
{
    u32 MODER;
    u32 OTYPER;
    u32 OSPEEDR;
    u32 PUPDR;
    u32 IDR;
    u32 ODR;
    u32 BSRR;
    u32 LCKR;
    u32 AFRL;
    u32 AFRH;
} GPIO_Type;
#define GPIOA ((GPIO_Type *)GPIOA_BASE)
#define GPIOB ((GPIO_Type *)GPIOB_BASE)

#define USART1_BASE 0x40011000
typedef struct
{
    u32 SR;
    u32 DR;
    u32 BRR;
    u32 CR1;
    u32 CR2;
    u32 CR3;
    u32 GTPR;
} USART_Type;
#define USART1 ((USART_Type *)USART1_BASE)

#define NVIC_BASE 0xE000E100
typedef struct
{
    u32 ISER[16];
    u32 ICER[16];
    u32 ISPR[16];
    u32 ICPR[16];
    u32 IABR[16];
    u32 reserved[48];
    u32 IPR[124];
} NVIC_Type;
#define NVIC ((NVIC_Type *)NVIC_BASE)

#define SYST_BASE 0xE000E010
typedef struct
{
    u32 CSR;
    u32 RVR;
    u32 CVR;
    u32 CALIB;
} SYST_Type;
#define SYST ((SYST_Type *)SYST_BASE)

#endif
