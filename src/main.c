#include "frdm153.h"
#include "delay.h"
#include "gpio.h"
#include <stdint.h>


void main(){

   pin_mode(3, 12, gpio, output);

   while(1){
      gpio_write(3, 12, high);
      delay_ms(1000);
      gpio_write(3, 12, low);
      delay_ms(1000);
   }
   // MRCC0_CC1_SET = (1<<0) | (1<<8);
   // MRCC0_RC1_SET = (1<<0) | (1<<8);
   // RGPIO3_PDDR |= (1<<12);
   // PORT3_PC0 = 0;
   // while(1){
   // RGPIO3_PTOR = (1<<12);
   // delay_ms(1000);
   // }
}
