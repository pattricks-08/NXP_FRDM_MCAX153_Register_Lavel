#include "frdm153.h"
#include "delay.h"
#include "main.h"
#include <stdint.h>


void main(){

   pin_mode(3, 13, gpio, output);
   pin_mode(2,4,gpio,input);

   while(1){

      gpio_write(3,13,high);
      delay_ms(1000);
      gpio_write(3,13,low);
      delay_ms(1000);
      
      
      
      // if(gpio_read(2,4) == 0){
      //    gpio_write(3,13,high);
      // }
      // else{
      //    gpio_write(3,13,low);
      // }
   }
}
