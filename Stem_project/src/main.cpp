#include <Arduino.h>
#include <WiFi.h>
#include <Wire.h>
#include <SPI.h>
#include "secrets.sh"

#define HDC1080_ADDR 0x40
#define STEMMA_ADDR 0x36

#define ALS_CS 8
#define ALS_SCLK 9
#define ALS_MISO 10

uint16_t readRegister(uint8_t reg)
{
    Wire.beginTransmission(HDC1080_ADDR);
    Wire.write(reg);
    Wire.endTransmission();

    delay(20);

    Wire.requestFrom(HDC1080_ADDR, 2);

    uint16_t value =
        ((uint16_t)Wire.read() << 8)
        | Wire.read();

    return value;
}

uint16_t readStemmaMoisture()
{
    Wire.beginTransmission(STEMMA_ADDR);

    Wire.write(0x0F);
    Wire.write(0x10);

    if (Wire.endTransmission() != 0)
    {
        return 0;
    }

    delay(5);

    Wire.requestFrom(STEMMA_ADDR, 2);

    if (Wire.available() < 2)
    {
        return 0;
    }

    uint8_t msb = Wire.read();
    uint8_t lsb = Wire.read();

    return ((uint16_t)msb << 8) | lsb;
}

uint8_t readAls()
{
    SPI.beginTransaction(
        SPISettings(
            1000000,
            MSBFIRST,
            SPI_MODE3
        )
    );

    digitalWrite(ALS_CS, LOW);

    uint8_t b1 = SPI.transfer(0x00);
    uint8_t b2 = SPI.transfer(0x00);

    digitalWrite(ALS_CS, HIGH);

    SPI.endTransaction();

    return b2;
}

void setup()
{
  Serial.begin(115200);

  delay(3000);

  Wire.begin(11, 12);
  Serial.println("HDC1080 test");

  Serial.println("Scanning I2C bus...");
  
  for(uint8_t address = 1; address < 127; address++){

    Wire.beginTransmission(address);

    if(Wire.endTransmission() == 0){
      Serial.print("Found device at 0x");
      Serial.println(address, HEX);
    }
  }

  Serial.println("I2C scan complete");

  pinMode(ALS_CS, OUTPUT);
  digitalWrite(ALS_CS, HIGH);

  SPI.begin(
    ALS_SCLK,
    ALS_MISO,
    -1
  );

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
  uint16_t rawTemperature = readRegister(0x00);
  uint16_t rawHumidity = readRegister(0x01);
  uint16_t moisture = readStemmaMoisture();
  uint8_t light = readAls();

  float temperature = (rawTemperature * 165.0f / 65536.0f) - 40.0f;
  float humidity = rawHumidity * 100.0f / 65536.0f;

  Serial.print("Temperature: ");
  Serial.print(temperature);
  Serial.println(" C");

  Serial.print("Humidity :");
  Serial.print(humidity);
  Serial.println(" %");

  Serial.print("Moisture: ");
  Serial.println(moisture);

  Serial.print("Light: ");
  Serial.println(light);

  Serial.println();

  delay(5000);
}