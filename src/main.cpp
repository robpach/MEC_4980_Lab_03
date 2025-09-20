#define MICRO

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