#include "frdm153.h"
#include "main.h"
#include <stdint.h>


void main(){

pin_mode(2, 0, adc, null);
adc_init();

   while(1){
      uint32_t adc_value = adc_read(2, 0);
      delay_ms(1000);
   }

}
//main.c

