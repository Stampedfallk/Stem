#include <Arduino.h>
#include "secrets.h"
#include "sensors.h"

void setup()
{
  /*
  Serial.println("Connecting to WiFi");

  WiFi.begin(ssid, password);

  while (WiFi.status() != WL_CONNECTED)
  {
    delay(500);
    Serial.print(".");
  }

  Serial.println();
  Serial.println("Connected");
  Serial.print("IP address: ");
  Serial.println(WiFi.localIP());*/
}

void loop()
{
  SensorData data = readSensors();

  delay(5000);
}