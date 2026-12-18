#include <Arduino.h>

#include <Matrix.hpp>

#define BAUDRATE        (9600U)
#define STR_BUFFER_SIZE (64U)

Matrix matrix;

static uint32_t prev_frame_time;
static uint32_t max_frame_time;
static uint32_t prev_time;
static uint32_t full_draw_counter;
static char str_buffer[STR_BUFFER_SIZE];

void setup() {
  // put your setup code here, to run once:
  Serial.begin(BAUDRATE);
  matrix.Setup();
}

void loop() {
  // put your main code here, to run repeatedly:
  uint32_t curr_time = millis();
  matrix.Update();

  if(matrix.MatrixDrawn)
  {
    matrix.MatrixDrawn = false;
    full_draw_counter++;
    max_frame_time += curr_time - prev_frame_time;
    prev_frame_time = curr_time;
  }

  if((curr_time - prev_time) >= 1000)
  {
    prev_time = curr_time;
    uint32_t avg_frame_time = max_frame_time / full_draw_counter;
    snprintf(str_buffer, STR_BUFFER_SIZE, "AVG TIME: %lu, COUNT: %lu", avg_frame_time, full_draw_counter);
    max_frame_time = 0;
    full_draw_counter = 0;
    Serial.println(str_buffer);
  }
}