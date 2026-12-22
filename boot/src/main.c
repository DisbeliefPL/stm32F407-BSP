#include <stdint.h>
#include "usart.h"
#include "reg.h"
typedef uint32_t u32;


#define SCB_VTOR *(volatile uint32_t *)0xE000ED08UL
#define SCB_ICSR *(volatile uint32_t *)0xE000ED04UL
//预留16KB给校验
#define APP_BASE 0x80008000UL
#define SRAM_BASE *(volatile uint32_t *)0x20000000UL
#define SRAM_END *(volatile uint32_t *)0x20020000UL

__attribute__((noreturn)) static void jump_to_app(u32 entry, u32 sp);
static int is_app(u32 entry, u32 sp);

static void jump_to_app(u32 entry, u32 sp)
{
    __asm volatile ("cpsid i" ::: "memory");

    //关外设:时钟与使能
    while ((USART1->SR & 0x07) != 0);
    USART1->CR1 = 0;
    RCC->AHB1ENR &= ~(1 << 0) | ~(1 << 1);
    RCC->APB2ENR &= ~(1 << 4);

    //关Systick与Systick和PendSV的中断
    SYST->CSR = 0;
    SYST->CVR = 0;
    SCB_ICSR = (1 << 25) | (1 << 27);

    //关NVIC中断
    for (int i = 0; i < 8; i++)
    {
        NVIC->ICER[i] = 0xFFFFFFFF;
        NVIC->ICPR[i] = 0xFFFFFFFF;
    }
    SCB_VTOR = APP_BASE;
    __asm volatile ("dsb" ::: "memory");
    __asm volatile ("isb" ::: "memory");
    __asm volatile ("msr msp, %0\n"
                    "bx %1"
            :
            : "r"(sp), "r"(entry)
            : "memory");
}

static int is_app(u32 entry, u32 sp)
{
    if (sp < SRAM_BASE || sp > SRAM_END)
        return 0;
    if ((sp & 0x07UL) != 0)
        return 0;
    if ((entry & 0x01UL) == 0)
        return 0;

    u32 entry_addr = entry & ~(0x01UL);
    if (entry_addr < SRAM_BASE || entry_addr > SRAM_END)
        return 0;

    return 1;
}


int main()
{
    const u32 *sv = (const u32 *)APP_BASE;
    u32 sp = sv[0];
    u32 entry = sv[1];
    USART_Init();
    if (is_app(entry, sp) == 0)
        return 0;
    USART_Send("Jump to app");
    jump_to_app(entry, sp);
}
