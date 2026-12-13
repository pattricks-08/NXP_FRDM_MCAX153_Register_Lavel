#include <stdint.h>
#include "frdm153.h"

#include "gpio.h"




uint32_t port_base;
uint8_t port;



// typedef enum
// {
//     gpio,
//     LPI2C0_SDA,
//     LPI2C0_SCL,
//     LPUART0_TX,
//     LPUART0_RX,
//     LPSPI0_SCK

// } pin_function_t;

// typedef enum
// {
//     input,
//     output
// } pin_direction_t;

// typedef enum
// {
//     high,
//     low
// } pin_state_t;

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
            MRCC0_CC1 = (MRCC0_CC1 & ~(1<<(port + 5))) | (1<<(port + 5));
            MRCC0_RC1 = (MRCC0_RC1 & ~(1<<(port + 5))) | (1<<(port + 5));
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
        default:
    }
}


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