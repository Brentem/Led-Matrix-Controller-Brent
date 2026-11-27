#include "my_gpio.h"

#include <avr/io.h>

typedef struct
{
    uint8_t pin_index;
    volatile uint8_t* port_addr;
} pair;

static uint8_t bitMaskArray[BIT_COUNT] =
{
    BIT_MASK_0,
    BIT_MASK_1,
    BIT_MASK_2,
    BIT_MASK_3,
    BIT_MASK_4,
    BIT_MASK_5,
    BIT_MASK_6,
    BIT_MASK_7
};

pair notInOrderPins[NOT_IN_ORDER_PIN_COUNT] =
{
    {.pin_index = PE0, .port_addr = &PORTE},
    {.pin_index = PE1, .port_addr = &PORTE},
    {.pin_index = PE4, .port_addr = &PORTE},
    {.pin_index = PE5, .port_addr = &PORTE},
    {.pin_index = PG5, .port_addr = &PORTG},
    {.pin_index = PE3, .port_addr = &PORTE},
    {.pin_index = PH3, .port_addr = &PORTH},
    {.pin_index = PH4, .port_addr = &PORTH},
    {.pin_index = PH5, .port_addr = &PORTH},
    {.pin_index = PH6, .port_addr = &PORTH},
    {.pin_index = PB4, .port_addr = &PORTB},
    {.pin_index = PB5, .port_addr = &PORTB},
    {.pin_index = PB6, .port_addr = &PORTB},
    {.pin_index = PB7, .port_addr = &PORTB},
};

// NOTE: Using an own-made function makes turning on the LEDs faster.
// NOTE: When using Arduino's digitalWrite, some LEDs in column 31 or 2 don't update quickly enough and thus have a delay.
// TODO: Refactor this function. (Maybe use AI?)
// TODO: Find out what makes Arduino's digitalWrite so slow. (Maybe use AI?)
void myDigitalWrite(uint8_t pin, uint8_t val)
{
    if(pin > MEGA_MAX_PIN_NUMBER)
    {
        return;
    }

    uint8_t filteredVal = FILTER_MASK & val;

    if((pin >= PORTA_MIN) && (pin <= PORTA_MAX))
    {
        uint8_t offset = pin - PORTA_MIN;
        uint8_t bitMask = bitMaskArray[offset];
        PORTA &= ~bitMask;
        PORTA |= filteredVal << offset;
    }
    else if((pin >= PORTC_MIN) && (pin <= PORTC_MAX))
    {
        uint8_t offset = REVERSE_PIN_START - (pin - PORTC_MIN);
        uint8_t bitMask = bitMaskArray[offset];
        PORTC &= ~bitMask;
        PORTC |= filteredVal << offset;
    }
    else if((pin >= PORTL_MIN) && (pin <= PORTL_MAX))
    {
        uint8_t offset = REVERSE_PIN_START - (pin - PORTL_MIN);
        uint8_t bitMask = bitMaskArray[offset];
        PORTD &= ~bitMask;
        PORTD |= filteredVal << offset;
    }
    else if((pin >= PORTF_MIN) && (pin <= PORTF_MAX))
    {
        uint8_t offset = (pin - PORTF_MIN);
        uint8_t bitMask = bitMaskArray[offset];
        PORTF &= ~bitMask;
        PORTF |= filteredVal << offset;
    }
    else if((pin >= PORTK_MIN) && (pin <= PORTK_MAX))
    {
        uint8_t offset = (pin - PORTK_MIN);
        uint8_t bitMask = bitMaskArray[offset];
        PORTK &= ~bitMask;
        PORTK |= filteredVal << offset;
    }
    else
    {
        if(pin > NOT_IN_ORDER_PIN_MAX)
        {
            // Only implemented not in order pins to 13
            return;
        }

        pair pin_pair = notInOrderPins[pin];
        uint8_t bitMask = (1 << pin_pair.pin_index);
        *(pin_pair.port_addr) &= ~bitMask;
        *(pin_pair.port_addr) |= filteredVal << pin_pair.pin_index;
    }
}

void SetColorPins(uint8_t val)
{
    PORTL &= ~COLOR_MASK;
    PORTL |= val << 2;
}
