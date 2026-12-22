#include <stdint.h>
#include "usart.h"

int main()
{
    USART_Init();
    USART_Send("You are in app");
    for ( ; ; )
    {

    }
    return 0;
}
