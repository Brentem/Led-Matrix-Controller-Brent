#include "Matrix.hpp"

extern "C"
{
    #include <avr/io.h>
    #include <avr/interrupt.h>
    #include "my_gpio.h"
}

static volatile bool _clkEnable = false;
static volatile bool _clkActive = false;
static volatile bool _clkSemaphore = false;
static volatile uint8_t _counter = 0;

static uint8_t colours[ADDRESS_COUNT]  = {RED, GREEN, BLUE, CYAN,
                                        MAGENTA, YELLOW, WHITE, BLACK};

ISR(TIMER1_COMPA_vect, ISR_BLOCK)
{
    if(_clkEnable)
    {
        ToggleClock();
        _clkActive = !_clkActive;
        _clkSemaphore = true;
    }
    else
    {
        uint8_t val = (_counter == 0) ? 1 : 0;
        SetLatchPin(val);

        val = (_counter == 1) ? 0 : 1;
        SetOEPin(val);

        _counter++;
    }
}

Matrix::Matrix()
{
    for(int j = 0; j < ADDRESS_COUNT; j++)
    {
        for(int i = 0; i < ROW_LENGTH; i++)
        {
            bool row_number_even = (j % 2) == 0;
            bool column_number_even = (i % 2) == 0;

            if(row_number_even)
            {
                colorBuffer[j][i] = (column_number_even) ? BLACK : colours[j];
            }
            else
            {
                colorBuffer[j][i] = (!column_number_even) ? BLACK : colours[j];
            }
        }
    }

    column = 0;
    address = 0;
    addressSet = false;
    dataLoaded = false;
    columnMax = false;
}

void Matrix::Setup()
{
    GPIO_Setup();

    // Activate Interrupt
    TCCR1A = 0;
    TCCR1A &= ~(1 << WGM10);
    TCCR1A &= ~(1 << WGM11);
    TCCR1B |= (1 << WGM12);

    TCCR1B &= ~(1 << CS12);
    TCCR1B |= (1 << CS11);
    TCCR1B &= ~(1 << CS10);

    TCNT1 = 0;
    OCR1A = 60; // This gives solid refresh rate where the average delta time is 16 ms.

    TIMSK1 = (1 << OCIE1A);

    sei();

    // End of Interrupt activation code
    SetLatchPin(0);
    SetOEPin(1);
    _clkEnable = true;
}

void Matrix::Update()
{
    if(address > 7)
    {
        address = 0;
        MatrixDrawn = true;
    }

    if(!addressSet)
    {
        addressSet = true;
        SetAddressPins(address);
    }

    if(!dataLoaded)
    {
        SetColorPins(colorBuffer[address][column]);
        column++;
        dataLoaded = true;
    }

    if(_clkSemaphore)
    {
        _clkSemaphore = false;
        dataLoaded = _clkActive;

        if(columnMax && !_clkActive)
        {
            column = 0;
            SetColorPins(0);
            address++;
            _clkEnable = false;
        }
    }

    columnMax = (column == ROW_LENGTH);

    if(_counter == 3)
    {
        _counter = 0;
        _clkEnable = true;
        addressSet = false;
    }
}