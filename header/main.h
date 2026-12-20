#ifndef PORT_CONFIG_H
#define PORT_CONFIG_H


#include <stdint.h>

typedef enum
{
    gpio,
    adc,
    LPI2C0_SDA,
    LPI2C0_SCL,
    LPUART0_TX,
    LPUART0_RX,
    LPSPI0_SCK

} pin_function_t;

typedef enum
{
    input,
    output,
    null
} pin_direction_t;

typedef enum
{
    high,
    low
} pin_state_t;

void pin_mode(uint8_t port, uint8_t pin, pin_function_t function, pin_direction_t direction);

void gpio_write(uint8_t port, uint8_t pin, pin_state_t state);
int gpio_read(uint8_t port, uint8_t pin);

void delay_us(uint32_t delayTime_us);
void delay_ms(uint32_t delayTime_ms);
int8_t adc_get_channel(uint8_t port, uint8_t pin);

#endif