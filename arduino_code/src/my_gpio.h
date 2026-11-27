#ifndef MY_GPIO_H
#define MY_GPIO_H

#include <stdint.h>

#define FILTER_MASK 0x01

#define BIT_MASK_0 0x01
#define BIT_MASK_1 0x02
#define BIT_MASK_2 0x04
#define BIT_MASK_3 0x08
#define BIT_MASK_4 0x10
#define BIT_MASK_5 0x20
#define BIT_MASK_6 0x40
#define BIT_MASK_7 0x80
#define BIT_COUNT 8

#define COLOR_MASK 0xFC

#define MEGA_MAX_PIN_NUMBER     (69U)
/*
    22 - 29 --> PA0 - PA7
    30 - 37 --> PC7 - PC0
    42 - 49 --> PL7 - PL0
    54 - 61 --> PF0 - PF7; Also analog pins
    62 - 69 --> PK0 - PK7; Also analog pins
*/
#define PORTA_MIN               (22U)
#define PORTA_MAX               (29U)
#define PORTC_MIN               (30U)
#define PORTC_MAX               (37U)
#define PORTL_MIN               (42U)
#define PORTL_MAX               (49U)
#define PORTF_MIN               (54U)
#define PORTF_MAX               (61U)
#define PORTK_MIN               (62U)
#define PORTK_MAX               (69U)

#define REVERSE_PIN_START       (7U)
#define NOT_IN_ORDER_PIN_COUNT  (14U)
#define NOT_IN_ORDER_PIN_MAX    (NOT_IN_ORDER_PIN_COUNT - 1)

void myDigitalWrite(uint8_t pin, uint8_t val);
void SetColorPins(uint8_t val);

#endif