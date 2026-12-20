#include "main.h"
#include "frdm153.h"
#include <stdint.h>

void adc_init(void){
            //disabling the clock from the MRCC
            MRCC0_CC0_RESET = (1 << 26);
            MRCC0_RC0_SET = (1 << 26);
            //disabling the automatic gate clock
            // MRCC0_ACC0 |= (0 << 26);
            //by defalut 12Mh clock is selected
            MRCC0_ADC0_CS |= (0x00UL << 0);
            // MRCC0_ADC0_CS |= (0x00 << 1);

            //reenable the clock 
            MRCC0_CC0_SET = (1UL << 26);

            //defining the CFG with default setting and the 5us startup delay
            ADC0_CFG = (ADC0_CFG & ~(0xFFUL << 16)) | (0x10UL << 16);

            ADC0_CTRL = (ADC0_CTRL & ~(0xFUL << 16)) | (0x8UL << 16);

            //enable the ADC
            ADC0_CTRL |= (1UL << 0); 
            // offset-calibration request
            ADC0_CTRL |= (1UL << 4);
            //waiting for it complition
            while(!(ADC0_STAT & (1UL << 10)));
            //requesting calibration
            ADC0_CTRL |= (1UL << 3);
            //waiting for it complition
            while (!(ADC0_GCR & (1UL << 24)));

            //gain configurations and calculations
            while(!(ADC0_GCC & (1UL << 24)));
            int16_t gain = (int16_t)(uint16_t)(ADC0_GCC & 0xFFFFUL);

            int64_t denominator = 131072LL - (int64_t)gain;
            int64_t numerator = 8589934592ULL;
            if (denominator <= 0)
                return;
            int32_t gcalr = ((numerator + (uint64_t)(denominator / 2)) / denominator);


            ADC0_GCR = (ADC0_GCR & ~(0x0001FFFFUL)) | (gcalr & 0x0001FFFFUL);
            ADC0_GCR |= (1UL << 24);
            //triger control
            ADC0_TCTRL0 = (ADC0_TCTRL0 & ~(0x7UL << 24))| (1UL << 24);

            


}

uint32_t adc_read(uint8_t port, uint8_t pin){
    int channel = adc_get_channel(port, pin);
            if(channel <0){
                return 0;
            }
            //configure CMDL channel
            ADC0_CMDL1 = (ADC0_CMDL1 & ~0x1FUL) | (uint32_t)channel;
            //software trigger
            ADC0_SWTRIG = (1UL << 0);
            //wait for compilition
            while((ADC0_FCTRL0 & (0x0FUL)) == 0);
            return (ADC0_RESFIFO0 >> 3 ) & 0xFFFUL;

}

int8_t adc_get_channel(uint8_t port, uint8_t pin)
{
    if (port != 2)
        return -1;

    switch (pin)
    {
        case 0:  return 0;  // ADC0_A0
        case 1:  return 1;  // ADC0_A1
        case 3:  return 2;  // ADC0_A2
        case 6:  return 3;  // ADC0_A3
        case 2:  return 4;  // ADC0_A4
        case 12: return 5;  // ADC0_A5
        case 16: return 6;  // ADC0_A6
        default: return -1;
    }
}