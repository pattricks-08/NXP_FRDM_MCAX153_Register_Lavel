#include "frdm153.h"
#include "delay.h"
#include "gpio.h"
#include <stdint.h>


void main(){

   pin_mode(3, 12, gpio, output);
   pin_mode(2,4,gpio,input);

   while(1){

      if(gpio_read(2,4) == 0){
         gpio_write(3,12,high);
      }
      else{
         gpio_write(3,12,low);
      }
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
