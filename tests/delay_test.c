
#include <stdint.h>

#define CORE_CLOCK_HZ 48000000U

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

    count = ((uint64_t)delayTime_us * CORE_CLOCK_HZ) / 1000000ULL;

    if (count > UINT32_MAX)
        count = UINT32_MAX;

    count /= 4U;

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

