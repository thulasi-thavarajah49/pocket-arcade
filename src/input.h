#ifndef INPUT_H
#define INPUT_H

#include <Arduino.h>

// Button masks
extern const uint8_t RIGHT_MASK;
extern const uint8_t TILT_LEFT_MASK;
extern const uint8_t UP_MASK;
extern const uint8_t START_MASK;
extern const uint8_t STOP_MASK;
extern const uint8_t TILT_RIGHT_MASK;
extern const uint8_t DOWN_MASK;
extern const uint8_t LEFT_MASK;

// Input functions
void initializeShiftRegister();
uint8_t readShiftRegister();
void updateInput();

bool isPressed(uint8_t mask);
bool wasJustPressed(uint8_t mask);
bool wasJustReleased(uint8_t mask);

uint8_t getCurrentInputs();
uint8_t getPressedButtons();

#endif