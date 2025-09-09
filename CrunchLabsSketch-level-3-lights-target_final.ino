#pragma region LICENSE
/*
  ************************************************************************************
  * MIT License
  *
  * Copyright (c) 2025 Crunchlabs LLC (Laser Tag: Stock Code)

  * Permission is hereby granted, free of charge, to any person obtaining a copy
  * of this software and associated documentation files (the "Software"), to deal
  * in the Software without restriction, including without limitation the rights
  * to use, copy, modify, merge, publish, distribute, sublicense, and/or sell
  * copies of the Software, and to permit persons to whom the Software is furnished
  * to do so, subject to the following conditions:
  *
  * The above copyright notice and this permission notice shall be included in all
  * copies or substantial portions of the Software.
  *
  * THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR IMPLIED,
  * INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY, FITNESS FOR A
  * PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL THE AUTHORS OR COPYRIGHT
  * HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER LIABILITY, WHETHER IN AN ACTION OF
  * CONTRACT, TORT OR OTHERWISE, ARISING FROM, OUT OF OR IN CONNECTION WITH THE SOFTWARE
  * OR THE USE OR OTHER DEALINGS IN THE SOFTWARE.
  *
  ************************************************************************************
*/
#pragma endregion LICENSE

//////////////////////////////////////////////////
//  LIBRARIES  //
//////////////////////////////////////////////////
#pragma region LIBRARIES
#define DECODE_NEC          // defines IR Protocol (Apple and Onkyo)
  
#include <Arduino.h>
#include <Servo.h>
#include <FastLED.h>


Servo servoMotor;

#pragma endregion LIBRARIES

// >>>>>>>>>>>>>>>>>>>>>>>>>>>> PIN DEFINITIONS <<<<<<<<<<<<<<<<<<<<<<<<<<<<
#pragma region PIN_DEFINITIONS

#define SERVO_PIN      9
#define TRIGGER_PIN     12
#define DATA_PIN     11
#define LED_NUM     8

int score = 0;
CRGB leds[LED_NUM];

#pragma endregion PIN_DEFINITIONS

//////////////////////////////////////////////////
//  S E T U P //
//////////////////////////////////////////////////
#pragma region SETUP
void setup() {
  servoMotor.attach(SERVO_PIN);
  FastLED.addLeds<WS2812B, DATA_PIN>(leds, LED_NUM);
  FastLED.setBrightness(2);
  for (int i = 0; i <= LED_NUM; i++) {
    leds[i] = CRGB::Black;
  }
  FastLED.show();

  pinMode(TRIGGER_PIN, INPUT);
  pinMode(LED_BUILTIN, OUTPUT);
}
#pragma endregion SETUP

//////////////////////////////////////////////////
//  L O O P //
//////////////////////////////////////////////////
#pragma region LOOP
void loop() {
  if (digitalRead(TRIGGER_PIN) == 1) {
    score = score + 1;
    updateScore(score, leds);
    FastLED.show();
    moveArm();
    delay(100);
  }

  if (score == 255) {
    score = 0;
  }
}
#pragma endregion LOOP

/////////////////////////////////////////////////
// F U N C T I O N S //
//////////////////////////////////////////////////
#pragma region FUNCTIONS

void moveArm() {
  int direction = random(1,3);
  if (direction == 1) {
    servoMotor.write(0);
  } else {
    servoMotor.write(180);
  }
  delay(random(50, 500));
  servoMotor.write(90);
  }

  void updateScore(int score, CRGB leds[]) {
    int scoreB = score;
    
    if (scoreB - 128 >= 0) {
      leds[7] = CRGB::White;
      scoreB = scoreB - 128;
    } else {
      leds[7] = CRGB::Black;
    }

    if (scoreB - 64 >= 0) {
      leds[6] = CRGB::White;
      scoreB = scoreB - 64;
    } else {
      leds[6] = CRGB::Black;
    }

    if (scoreB - 32 >= 0) {
      leds[5] = CRGB::White;
      scoreB = scoreB - 32;
    } else {
      leds[5] = CRGB::Black;
    }

    if (scoreB - 16 >= 0) {
      leds[4] = CRGB::White;
      scoreB = scoreB - 16;
    } else {
      leds[4] = CRGB::Black;
    }

    if (scoreB - 8 >= 0) {
      leds[3] = CRGB::White;
      scoreB = scoreB - 8;
    } else {
      leds[3] = CRGB::Black;
    }

    if (scoreB - 4 >= 0) {
      leds[2] = CRGB::White;
      scoreB = scoreB - 4;
    } else {
      leds[2] = CRGB::Black;
    }

    if (scoreB - 2 >= 0) {
      leds[1] = CRGB::White;
      scoreB = scoreB - 2;
    } else {
      leds[1] = CRGB::Black;
    }

    if (scoreB - 1 >= 0) {
      leds[0] = CRGB::White;
      scoreB = scoreB - 1;
    } else {
      leds[0] = CRGB::Black;
    }

    return leds;
  }

  #pragma endregion FUNCTIONS