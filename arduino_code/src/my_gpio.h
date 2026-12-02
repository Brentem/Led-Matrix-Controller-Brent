#ifndef MY_GPIO_H
#define MY_GPIO_H

#include <avr/io.h>
#include <stdint.h>

#define COLOR_MASK 0xFC
#define ADDRESS_MASK 0x07
#define LATCH_MASK 0x06
#define LATCH_MASK_NEW 0x10
#define OE_MASK 0x80

#define PORTB_MASK 0x07

void GPIO_Setup();

inline void SetColorPins(uint8_t val)
{
    PORTL &= ~COLOR_MASK;
    PORTL |= val << 2;
}

inline void SetAddressPins(uint8_t val)
{
    PORTF &= ~ADDRESS_MASK;
    PORTF |= val;
}

inline void ToggleClock()
{
    PORTH ^= 0x20;
}

inline void SetLatchPins(uint8_t val)
{
    uint8_t lat = (val << 2) & LATCH_MASK_NEW;
    uint8_t oe = (val << 6) & OE_MASK;

    PORTB &= ~LATCH_MASK_NEW;
    PORTB |= lat;

    PORTH &= ~OE_MASK;
    PORTH |= oe;
}

#endif