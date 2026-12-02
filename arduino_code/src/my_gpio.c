#include "my_gpio.h"

void GPIO_Setup()
{
    DDRB |= LATCH_MASK_NEW;
    DDRF |= ADDRESS_MASK;
    DDRH |= 0x60;
    DDRL |= COLOR_MASK;
}
