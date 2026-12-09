#include <stdint.h>
#include "frdm153.h"

#define input 0
#define output 1

uint32_t port_base;
uint8_t port;

#define PORT0_base 0x400BC000UL

typedef enum
{
    gpio,
    LPI2C0_SDA,
    LPI2C0_SCL,
    LPUART0_TX,
    LPUART0_RX,
    LPSPI0_SCK

} pin_function_t;

void pin_mode(uint8_t port, uint8_t pin, pin_function_t function){
    // this function enables the clocks for port and sets the funtion fro PCR and also enables the GPIO periferial according to port
    if(port < 1 || port > 3){
        return;
        printf("Invalid port number. Valid ports are 1, 2, and 3.\n");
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
            MRCC0_CC1_SET = (1<<31);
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
            printf("Invalid port number. Valid ports are 1, 2, and 3.\n");
    }
    uint32_t *PCR = (uint32_t *)(port_base + 0x80UL + (pin * 4));
    switch(function){
        case gpio:
            *PCR = (*PCR & ~(0xFUL << 8)) | (0x0UL << 8);
            MRCC0_CC1_SET = (MRCC0_CC1_SET & ~(1<<(port + 4))) | (1<<port + 4);
            break;
        default:
    }
}



void gpio_mode(uint8_t port, uint8_t gpio, uint8_t pin, uint8_t direction){

}

void gpio_write(uint8_t port, uint8_t gpio, uint8_t pin, uint8_t state){


}