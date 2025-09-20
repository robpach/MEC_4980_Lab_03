// Example-05_ScrollFlip.ino
//
// This is a library written for SparkFun Qwiic OLED boards that use the SSD1306.
//
// SparkFun sells these at its website: www.sparkfun.com
//
// Do you like this library? Help support SparkFun. Buy a board!
//
//   Micro OLED             https://www.sparkfun.com/products/14532
//   Transparent OLED       https://www.sparkfun.com/products/15173
//   "Narrow" OLED          https://www.sparkfun.com/products/17153
//
//
// Written by Kirk Benell @ SparkFun Electronics, March 2022
//
// This library configures and draws graphics to OLED boards that use the
// SSD1306 display hardware. The library only supports I2C.
//
// Repository:
//     https://github.com/sparkfun/SparkFun_Qwiic_OLED_Arduino_Library
//
// Documentation:
//     https://sparkfun.github.io/SparkFun_Qwiic_OLED_Arduino_Library/
//
//
// SparkFun code, firmware, and software is released under the MIT License(http://opensource.org/licenses/MIT).
//
// SPDX-License-Identifier: MIT
//
//    The MIT License (MIT)
//
//    Copyright (c) 2022 SparkFun Electronics
//    Permission is hereby granted, free of charge, to any person obtaining a copy of this software and
//    associated documentation files (the "Software"), to deal in the Software without restriction,
//    including without limitation the rights to use, copy, modify, merge, publish, distribute, sublicense,
//    and/or sell copies of the Software, and to permit persons to whom the Software is furnished to
//    do so, subject to the following conditions:
//    The above copyright notice and this permission notice shall be included in all copies or substantial
//    portions of the Software.
//    THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR IMPLIED, INCLUDING BUT
//    NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY, FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT.
//    IN NO EVENT SHALL THE AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER LIABILITY,
//    WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM, OUT OF OR IN CONNECTION WITH THE
//    SOFTWARE OR THE USE OR OTHER DEALINGS IN THE SOFTWARE.
//
//////////////////////////////////////////////////////////////////////////////////////////
// Example 5 for the SparkFun Qwiic OLED Arduino Library
//
// >> Overview <<
//
// This demo shows the various display options - scrolling, flipping, invert.
//
// NOTE: Scrolling isn't supported on the Transparent OLED
//
//////////////////////////////////////////////////////////////////////////////////////////
//
// >>> SELECT THE CONNECTED DEVICE FOR THIS EXAMPLE <<<
//
// The Library supports three different types of SparkFun boards. The demo uses the following
// defines to determine which device is being used. Uncomment the device being used for this demo.
//
// The default is Micro OLED

#define MICRO
// #define NARROW
// #define TRANSPARENT

//////////////////////////////////////////////////////////////////////////////////////////

#include <stdint.h>
#include <Wire.h>
#include <SPI.h>
#include <Adafruit_Sensor.h>
#include <Adafruit_BME280.h>
#include <SparkFun_Qwiic_OLED.h>

#define SEALEVELPRESSURE_HPA (1013.25)

Adafruit_BME280 bme;

#if defined(TRANSPARENT)
QwiicTransparentOLED myOLED;
const char *deviceName = "Transparent OLED";

#elif defined(NARROW)
QwiicNarrowOLED myOLED;
const char *deviceName = "Narrow OLED";

#else
QwiicMicroOLED myOLED;
const char *deviceName = "Micro OLED";

#endif

int yoffset;
float targetTemperature = 20.0;
char degreeSys[] = "C";

int pinButton = 9;
int upButton = 6;
int downButton = 5;
int led = 10;
bool prevPressed = false;
bool prevUp = false;
bool prevDown = false;

enum MachineStates
{
  DisplayTemps,
  SetTemp,
  ChooseSystem
};

MachineStates currentState;

void setup()
{
  pinMode(pinButton, INPUT_PULLDOWN);
  pinMode(upButton, INPUT_PULLDOWN);
  pinMode(downButton, INPUT_PULLDOWN);
  pinMode(led, OUTPUT);
  currentState = DisplayTemps;
  delay(3000);
  Serial.begin(115200);
  Serial.println("BME280 test");
  if (!bme.begin(0x77, &Wire))
  {
    Serial.println("Could not find a valid BME280 sensor, check wiring!");
    while (1)
      ;
  }
  delay(500);

  if (!myOLED.begin())
  {

    Serial.println("- Device Begin Failed");
    while (1)
      ;
  }

  yoffset = (myOLED.getHeight() - myOLED.getFont()->height) / 2;

  delay(1000);
}

float CtoF(float temp)
{
  return (temp * 9 / 5) + 32;
}

float tempc;

void loop()
{
  if (digitalRead(pinButton) == HIGH && !prevPressed)
  {
    currentState = (MachineStates)(((int)currentState + 1) % 3);
    prevPressed = true;
  }
  prevPressed = (digitalRead(pinButton) == HIGH);
  char myNewText[50];
  float tempc = bme.readTemperature();
  if (tempc < targetTemperature)
  {
    digitalWrite(led, HIGH);
  } else
    {
      digitalWrite(led, LOW);
    }
  
  if (currentState == DisplayTemps)
  {
    float temp = bme.readTemperature();
    if (degreeSys[0] == 'F')
    {
      temp = CtoF(temp);
      sprintf(myNewText, "T: %.1f%s", temp, degreeSys);
      myOLED.erase();
      myOLED.text(3, yoffset, myNewText);
      sprintf(myNewText, "Tt: %.1f%s", CtoF(targetTemperature), degreeSys);
      myOLED.text(3, yoffset + 10, myNewText);
      myOLED.display();
    }
    if (degreeSys[0] == 'C')
    {
      sprintf(myNewText, "T: %.1f%s", temp, degreeSys);
      myOLED.erase();
      myOLED.text(3, yoffset, myNewText);
      sprintf(myNewText, "Tt: %.1f%s", targetTemperature, degreeSys);
      myOLED.text(3, yoffset + 10, myNewText);
      myOLED.display();
    }
  }
  else if (currentState == SetTemp)
  {
    float temp = bme.readTemperature();
    if (degreeSys[0] == 'F')
    {
      temp = CtoF(temp);
      sprintf(myNewText, "Tt: %.1f%s", CtoF(targetTemperature), degreeSys);
      myOLED.erase();
      myOLED.text(3, yoffset, myNewText);
      myOLED.display();
      if (digitalRead(upButton) == HIGH)
      {
        delay(250);
        targetTemperature++;
      }
      else if (digitalRead(downButton) == HIGH)
      {
        delay(250);
        targetTemperature--;
      }
    }
    else
    {
      sprintf(myNewText, "Tt: %.1f%s", targetTemperature, degreeSys);
      myOLED.erase();
      myOLED.text(3, yoffset, myNewText);
      myOLED.display();
      if (digitalRead(upButton) == HIGH)
      {
        delay(250);
        targetTemperature++;
      }
      else if (digitalRead(downButton) == HIGH)
      {
        delay(250);
        targetTemperature--;
      }
    }
  }
  else if (currentState == ChooseSystem)
  {
    sprintf(myNewText, "System: %s", degreeSys);
    myOLED.erase();
    myOLED.text(3, yoffset, myNewText);
    myOLED.display();
    if (digitalRead(upButton) == HIGH)
    {
      delay(250);
      if (degreeSys[0] == 'C')
        strcpy(degreeSys, "F");
      else
        strcpy(degreeSys, "C");
    }
    else if (digitalRead(downButton) == HIGH)
    {
      delay(250);
      if (degreeSys[0] == 'F')
        strcpy(degreeSys, "C");
      else
        strcpy(degreeSys, "F");
    }
  }
}