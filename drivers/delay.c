
#include <stdint.h>
#include "delay.h"

static void DelayLoop(uint32_t count)
{
    __asm volatile(
        "mov r0, %0          \n"
        "1:                  \n"
        "sub r0, r0, #1      \n"
        "cmp r0, #0          \n"
        "bne 1b              \n"
        :
        : "l"(count)
        : "r0", "cc"
    );
}

void delay_us(uint32_t delayTime_us)
{
    uint64_t count;

    if (delayTime_us == 0U)
        return;

    count = (uint64_t)delayTime_us * 6U;

    if (count > UINT32_MAX)
        count = UINT32_MAX;

    if (count == 0U)
        count = 1U;

    DelayLoop((uint32_t)count);
}

void delay_ms(uint32_t delayTime_ms)
{
    while (delayTime_ms--)
    {
        delay_us(1000U);
    }
}

