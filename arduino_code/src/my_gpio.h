#ifndef MY_GPIO_H
#define MY_GPIO_H

#include <avr/io.h>
#include <stdint.h>

#define COLOR_MASK 0xFC
#define ADDRESS_MASK 0x07
#define LATCH_MASK 0x10
#define OE_MASK 0x40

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

// Each pin is written once with its final value, so it never glitches low.
inline void SetLatchPin(uint8_t val)
{
    if (val)
        PORTB |= LATCH_MASK;
    else
        PORTB &= ~LATCH_MASK;
}

inline void SetOEPin(uint8_t val)
{
    if (val)
        PORTH |= OE_MASK;
    else
        PORTH &= ~OE_MASK;
}

#endif