#include <stdint.h>
#include "frdm153.h"
#include "main.h"




uint32_t port_base;
uint8_t port;


void pin_mode(uint8_t port, uint8_t pin, pin_function_t function, pin_direction_t direction){
    // this function enables the clocks for port and sets the funtion fro PCR and also enables the GPIO periferial according to port
    if(port < 0 || port > 3){
        
        // printf("Invalid port number. Valid ports are 1, 2, and 3.\n");
        return;
    }
    switch(port){
         case 0:
            MRCC0_CC0_SET = (1<<29);
            MRCC0_RC0_SET = (1<<29);
            port_base = PORT0_base + 0;
            port = 0;
            break;
         case 1:
            MRCC0_CC0_SET = (1<<30);
            MRCC0_RC0_SET = (1<<30);
            port_base = PORT0_base + 0x1000UL;
            port = 1;
            break;
         case 2:
            MRCC0_CC0_SET = (1<<31);
            MRCC0_RC0_SET = (1<<31);
            port_base = PORT0_base + 0x2000UL;
            port = 2;
            break;
         case 3:
            MRCC0_CC1_SET = (1<<0);
            MRCC0_RC1_SET= (1<<0);
            port_base = PORT0_base + 0x3000UL;
            port = 3;
            break;
         default:
            // printf("Invalid port number. Valid ports are 1, 2, and 3.\n");
    }
    //PCR is Pin_control
    volatile uint32_t *PCR = (uint32_t *)(port_base + 0x80UL + (pin * 4));
    //PDDR is register uesd to set the direction of the gpio pin
    volatile uint32_t *PDDR = (uint32_t *)(RGPIO0_base + 0x54UL + (port * 0x1000UL));
    switch(function){
        case gpio:
            //targetting bit 8-11 and manuplating with 0 to get gpio
            *PCR = (*PCR & ~(0xFUL << 8)) | (0x0UL << 8);
            MRCC0_CC1_SET = (1<<(port + 5));
            MRCC0_RC1_SET = (1<<(port + 5)); 
            
            //targetting the given bit in pddr and setting it according to the direction
            if(direction == input){
                        *PCR |= (1UL << 12);                     // IBE: input buffer on
                        *PCR |= (1UL << 1) | (0UL << 0);         // PE=1, PS=1: pull-up (use PS=0 for pull-down)
                        *PDDR &= ~(1UL << pin);
                // *PDDR = (*PDDR & ~(1UL << pin)) | (0UL << pin);
            } else if(direction == output){
                *PDDR = (*PDDR & ~(1UL << pin)) | (1UL << pin);
            }
            break;
        
        case adc:
            if(port != 2 || (pin != 0 && pin != 1 && pin != 3 && pin != 6 && pin != 2 && pin != 12 && pin != 16 )){
                return;
            }
            //desable the input digital buffer and pull resistor
            *PCR |= (1UL << 12) | (1UL << 1);
            int channel = adc_get_channel(port, pin);
            //configure CMDL channel
            ADC0_CMDL1 = (ADC0_CMDL1 & ~0x1FUL) | (uint32_t)channel;
            break; 

        case uart:
            // indentifying the LPUART frm the port and pins and validation of the same
            if((port == 0 && pin == 3 && direction == tx) || (port == 0 && pin == 2 && direction == rx)){
                LPUART0_CS = (0x0 << 0); // clock selection for LPUART0
                MRCC0_CC0_SET = (1 << 19); // set the clock for LPUART0
                MRCC0_RC0_SET = (1 << 19); // relese the uart form the reset
                if(pin == 3 && direction == tx){
                    *PCR = (*PCR & ~((0x1FUL << 8) | (0UL << 12))) | (0x02UL << 8); // set the function for lpuart0 and disable the input buffer
                } else if(pin == 2 && direction == rx){
                    *PCR = (*PCR & ~((0x1FUL << 8) | (1UL << 12))) | (0x02UL << 8);  // set the function for lpuart0 and enable the input buffer
                }
            }
            else if((port == 1 && pin == 9 && direction == tx) || (port == 1 && pin == 8 && direction == rx)){
                LPUART1_CS = (0x0 << 0); // clock selection for LPUART1
                MRCC0_CC0_SET = (1 << 20); // set the clock for LPUART1
                MRCC0_RC0_SET = (1 << 20); // relese the uart form the reset
                if(pin == 9 && direction == tx){
                    *PCR = (*PCR & ~((0x1FUL << 8) | (0UL << 12))) | (0x02UL << 8); // set the function for lpuart0 and disable the input buffer
                } else if(pin == 8 && direction == rx){
                    *PCR = (*PCR & ~((0x1FUL << 8) | (1UL << 12))) | (0x02UL << 8);  // set the function for lpuart0 and enable the input buffer
                }
            }
            else if((port == 1 && pin == 13 && direction == tx) || (port == 1 && pin == 12 && direction == rx)){
                LPUART2_CS = (0x0 << 0); // clock selection for LPUART2
                MRCC0_CC0_SET = (1 << 21); // set the clock for LPUART2
                MRCC0_RC0_SET = (1 << 21); // relese the uart form the reset
                if(pin == 13 && direction == tx){
                    *PCR = (*PCR & ~((0x1FUL << 8) | (0UL << 12))) | (0x03UL << 8); // set the function for lpuart0 and disable the input buffer
                } else if(pin == 12 && direction == rx){
                    *PCR = (*PCR & ~((0x1FUL << 8) | (1UL << 12))) | (0x03UL << 8);  // set the function for lpuart0 and enable the input buffer
                }
            }
            else{
                return; // select appropriate pins and port for UART
            }

        default:

    }
}


