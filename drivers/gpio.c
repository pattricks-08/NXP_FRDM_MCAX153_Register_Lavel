#include <stdint.h>
#include "frdm153.h"
#include "main.h"
void gpio_write(uint8_t port, uint8_t pin, pin_state_t state){
    if(port < 0 || port > 3 || pin < 0 || pin > 31){
        // printf("Invalid parameters ");
        return;
    }
    volatile uint32_t *PDOR = (uint32_t *) (RGPIO0_base + 0x40UL + (port * 0x1000UL));
    if(state == high){
        *PDOR = (*PDOR & ~(1UL << pin)) | (1UL << pin);
    } else if(state == low){
        *PDOR = (*PDOR & ~(1UL << pin)) | (0UL << pin);
    }

}

int gpio_read(uint8_t port, uint8_t pin){
      if(port < 0 || port > 3 || pin < 0 || pin > 31){
        // printf("Invalid parameters ");
        return -1;
    }
    volatile uint32_t *PDIR = (uint32_t *)(RGPIO0_base + 0x50UL+ (port * 0x1000UL));
    int value  = (*PDIR >> pin) & 0x1UL;
    return value;
}