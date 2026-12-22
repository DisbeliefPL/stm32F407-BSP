#include "reg.h"
#include "usart.h"
#include <stdint.h>
#define PIN_MASK_1(PIN) ~(1 << PIN)
#define PIN_MASK_2(PIN) ~(3 << PIN*2)

void USART_Init()
{
    RCC->AHB1ENR |= (1 << 0) | (1 << 1);
    RCC->APB2ENR |= (1 << 4);

    GPIOA->MODER &= PIN_MASK_2(6) | PIN_MASK_2(7);
    GPIOA->MODER |= (1 << 6*2) | (1 << 7*2);
    GPIOA->OTYPER &= PIN_MASK_1(6) | PIN_MASK_1(7);
    GPIOA->OSPEEDR &= PIN_MASK_2(6) | PIN_MASK_2(7);
    GPIOA->OSPEEDR |= (1 << 6*2) | (1 << 7*2);
    GPIOA->PUPDR &= PIN_MASK_2(6) | PIN_MASK_2(7);
    
    GPIOB->MODER &= PIN_MASK_2(6) | PIN_MASK_2(7);
    GPIOB->MODER |= (2 << 6*2) | (2 << 7*2);
    GPIOB->OTYPER &= PIN_MASK_1(6);
    GPIOB->OSPEEDR &= PIN_MASK_2(6);
    GPIOB->OSPEEDR |= (1 << 6*2);
    GPIOB->PUPDR &= PIN_MASK_2(7);
    GPIOB->PUPDR |= (1 << 7*2);
    GPIOB->AFRL = (7 << 7*4) | (7 << 6*4);

    USART1->BRR = 139;
    USART1->CR1 |= (1 << 2) | (1 << 3) | (1 << 13);
}

void USART_SendChar(const char c)
{
    while ((USART1->SR & 0x07) != 0);
    USART1->DR = (uint32_t)(uint8_t)c;
}

void USART_Send(const char *str)
{
    for (int i = 0; str[i] != '\0'; i++)
    {
        USART_SendChar(str[i]);
    }
}
