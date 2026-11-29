#include <Arduino.h>

#define IR_SENSOR_PIN 27

void setup()
{
  Serial.begin(115200);
  pinMode(IR_SENSOR_PIN, INPUT);

  Serial.println("IR Sensor Initialized");
}

void loop()
{
  int sensorValue = digitalRead(IR_SENSOR_PIN);

  Serial.print("IR Sensor Value: ");
  Serial.print(sensorValue);

  if (sensorValue == LOW)
  {
    Serial.println(" | Object Detected");
  }
  else
  {
    Serial.println(" | No Object Detected");
  }

  delay(200);
}
