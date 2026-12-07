#include "frdm153.h"
#include <stdint.h>

void delay(volatile uint32_t count){
    while(count--){
        __asm("NOP");
    }
}

void main(){
   MRCC0_CC1_SET = (1<<0) | (1<<8);
   MRCC0_RC1_SET = (1<<0) | (1<<8);
   RGPIO3_PDDR |= (1<<0);
   PORT3_PC0 = 0;
   while(1){
   RGPIO3_PTOR = (1<<0);
   delay(8727000);
   }
}