#include <Arduino.h>
#include <stdint.h>

#include <SimpleMatrixDrawer.hpp>

extern "C"
{
  #include "my_gpio.h"
}

#define TIME_IN_MS      (1000U)
#define BAUDRATE        (9600U)
#define STR_BUFFER_SIZE (64U)

#define CLK 8
#define OE  9
#define LAT 10
#define A   A0
#define B   A1
#define C   A2

IOFunction function
{
  .pinModePtr = pinMode,
  .digitalWritePtr = myDigitalWrite,
  .setColorPins = SetColorPins
};

RowPinLayout rowLayout
{
  .clk = CLK,
  .r1 = 47,
  .g1 = 46,
  .b1 = 45,
  .r2 = 44,
  .g2 = 43,
  .b2 = 42
};

MatrixPinLayout matrixLayout
{
  .oe = OE,
  .lat = LAT,
  .addrA = A,
  .addrB = B,
  .addrC = C
};

MatrixTimer rowTimer(micros);
SimpleRowDrawer rowDrawer(rowTimer, rowLayout, function);

MatrixTimer matrixTimer(micros);
SimpleMatrixDrawer matrixDrawer(rowDrawer, matrixTimer, matrixLayout, function);

static uint32_t prev_time;
// static uint32_t matrix_draw_calls;
// static uint32_t second_counter;
static uint32_t full_draw_counter;
static char str_buffer[STR_BUFFER_SIZE];

void setup() {
  // put your setup code here, to run once:
  Serial.begin(BAUDRATE);
  matrixDrawer.Setup();
  matrixDrawer.TempFunction();
}

void loop() {
  // put your main code here, to run repeatedly:
  uint32_t curr_time = millis();
  // if((curr_time - prev_time) >= TIME_IN_MS)
  // {
  //   prev_time = curr_time;
  //   second_counter++;
  //   Serial.print(second_counter);
  //   Serial.print(" - ");
  //   Serial.print("Draw Calls in second: ");
  //   Serial.println(matrix_draw_calls);
  //   matrix_draw_calls = 0;
  // }

  if(matrixDrawer.DrawFinished())
  {
    full_draw_counter++;
    uint32_t delta_time = curr_time - prev_time;
    prev_time = curr_time;
    snprintf(str_buffer, STR_BUFFER_SIZE, "%lu - DeltaTime: %lu",
      full_draw_counter, delta_time);
    Serial.println(str_buffer);
  }

  matrixDrawer.Draw();
  // matrix_draw_calls++;
}