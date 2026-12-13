#ifndef GPIO_H
#define GPIO_H

#include <stdint.h>

typedef enum
{
    gpio,
    LPI2C0_SDA,
    LPI2C0_SCL,
    LPUART0_TX,
    LPUART0_RX,
    LPSPI0_SCK

} pin_function_t;

typedef enum
{
    input,
    output
} pin_direction_t;

typedef enum
{
    high,
    low
} pin_state_t;

void pin_mode(uint8_t port, uint8_t pin, pin_function_t function, pin_direction_t direction);

void gpio_write(uint8_t port, uint8_t pin, pin_state_t state);
int gpio_read(uint8_t port, uint8_t pin);

#endif