#include <stdint.h>
typedef uint32_t u32;
typedef void (*irFunc)(void);

extern u32 _estack;
extern u32 _isdata;
extern u32 _sdata;
extern u32 _edata;
extern u32 _sbss;
extern u32 _ebss;
extern int main();

void Reset_Handler();
void Default_Handler();

__attribute__((section(".isr_vector"), used))
const irFunc g_isrVector[98] = {
    [0] = (irFunc)&_estack,
    [1] = Reset_Handler,
    [2 ... 97] = Default_Handler
};

void Reset_Handler()
{
    const u32 *src = &_isdata;
    u32 *dst = &_sdata;
    while (dst < &_edata)
        *dst++ = *src++;
    dst = &_sbss;
    while (dst < &_ebss)
        *dst++ = 0;
    main();
    for ( ; ; )
    {
    }
}

void Default_Handler()
{
    for ( ; ; )
    {
    }
}
