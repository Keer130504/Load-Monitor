#include "EmonLib.h"

EnergyMonitor emon;

#define vCalibration 234.26
#define currCalibration 10.6

#define MASTER_RELAY 26
#define DEVICE_RELAY 25

float baselineVoltage = 0;
float voltageSum = 0;
int sampleCount = 0;

bool baselineReady = false;

String command = "";

void setup()
{
  Serial.begin(115200);

  analogReadResolution(12);

  analogSetPinAttenuation(35, ADC_11db);
  analogSetPinAttenuation(34, ADC_11db);

  emon.voltage(35, vCalibration, 0);
  emon.current(34, currCalibration);

  pinMode(MASTER_RELAY, OUTPUT);
  pinMode(DEVICE_RELAY, OUTPUT);

  digitalWrite(MASTER_RELAY, HIGH);
  digitalWrite(DEVICE_RELAY, HIGH);
}

void loop()
{

  // RECEIVE COMMAND FROM WEBSITE
  if (Serial.available())
  {
    command = Serial.readStringUntil('\n');
    command.trim();

    if (command == "MASTER_OFF")
    {
      digitalWrite(MASTER_RELAY, LOW);
    }

    if (command == "MASTER_ON")
    {
      digitalWrite(MASTER_RELAY, HIGH);
    }

    if (command == "DEVICE_OFF")
    {
      digitalWrite(DEVICE_RELAY, LOW);
    }

    if (command == "DEVICE_ON")
    {
      digitalWrite(DEVICE_RELAY, HIGH);
    }
  }


  // SENSOR MEASUREMENT
  emon.calcVI(40, 2000);

  float voltage = emon.Vrms;
  float current = emon.Irms;


  // BASELINE DETECTION
  if (!baselineReady)
  {
    if (voltage > 100 && voltage < 300)
    {
      voltageSum += voltage;
      sampleCount++;

      if (sampleCount == 5)
      {
        baselineVoltage = voltageSum / 5.0;
        baselineReady = true;
      }
    }
  }

  float voltageDrop = 0;

  if (baselineReady)
  {
    voltageDrop = baselineVoltage - voltage;
  }


  // SEND DATA TO WEBSITE
  Serial.print(voltage);
  Serial.print(",");
  Serial.print(current);
  Serial.print(",");
  Serial.println(voltageDrop);

  delay(500);
}