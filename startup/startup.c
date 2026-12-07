#include <stdint.h>

extern uint32_t _estack, _sidata, _sdata, _edata, _sbss, _ebss;
int main(void);
void Reset_Handler(void);

void Default_Handler(void){ while(1); }
void NMI_Handler(void)        __attribute__((weak, alias("Default_Handler")));
void HardFault_Handler(void)  __attribute__((weak, alias("Default_Handler")));

__attribute__((section(".isr_vector"), used))
void (* const vector_table[])(void) = {
    (void (*)(void))&_estack,   // 0: initial stack pointer
    Reset_Handler,              // 1: reset
    NMI_Handler,                // 2
    HardFault_Handler,          // 3
    Default_Handler,            // 4: MemManage
    Default_Handler,            // 5: BusFault
    Default_Handler,            // 6: UsageFault
    Default_Handler,            // 7: SecureFault
    0, 0, 0,                    // 8-10 reserved
    Default_Handler,            // 11: SVC
    Default_Handler,            // 12: DebugMon
    0,                          // 13 reserved
    Default_Handler,            // 14: PendSV
    Default_Handler,            // 15: SysTick
    // device IRQs (16+) go here when you need them
};

void Reset_Handler(void){
    uint32_t *src = &_sidata, *dst = &_sdata;
    while(dst < &_edata) *dst++ = *src++;      // copy .data from flash to RAM
    for(dst = &_sbss; dst < &_ebss; ) *dst++ = 0;   // zero .bss
    main();
    while(1);
}
