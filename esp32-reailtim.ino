#include <FS.h>
#include <SPI.h>
#include <SD.h>
#include <Wire.h>
#include <Adafruit_BME680.h>
#include "DHT.h"

#define SD_CS 5
#define DHTPIN 4
#define DHTTYPE DHT22

Adafruit_BME680 bme;
DHT dht(DHTPIN, DHTTYPE);

unsigned long lastMillis = 0;
unsigned long count = 0;

void setup() {
  Serial.begin(115200);
  
  delay(2000); 
  Serial.println("--- SYSTEM START ---");
  
  Wire.begin();
  
  while (!bme.begin()) {
    Serial.println("Failed to find BME688");
    delay(1000);
  }
  Serial.println("[BME688 Connected]");

  bme.setTemperatureOversampling(BME680_OS_8X);
  bme.setHumidityOversampling(BME680_OS_2X);
  bme.setPressureOversampling(BME680_OS_4X);
  bme.setIIRFilterSize(BME680_FILTER_SIZE_3);
  bme.setGasHeater(320, 150); 

  dht.begin();
  Serial.println("[DHT22 Connected]");

  while (!SD.begin(SD_CS)) {
    Serial.println("Failed to find sd card");
    delay(1000);
  }
  Serial.println("Sd card connected");
  Serial.println("Start collecting data every 50ms ");
}

void loop() {
  unsigned long currentMillis = millis();

  if (currentMillis - lastMillis >= 50) {
    lastMillis = currentMillis;
    count++;

    if (bme.performReading()) {
      float bme_temp = bme.temperature;
      float bme_humi = bme.humidity;
      
      float dht_temp = dht.readTemperature(); 
      float dht_humi = dht.readHumidity();

      unsigned long writeStart = micros();
      
      File dataFile = SD.open("/basic_test.csv", FILE_APPEND);
      if (dataFile) {
        dataFile.printf("%lu,%lu,%.2f,%.2f,%.2f,%.2f\n", 
                        count, currentMillis, bme_temp, bme_humi, dht_temp, dht_humi);
        dataFile.close();
      }
      
      unsigned long writeEnd = micros();
      unsigned long latency = writeEnd - writeStart;

      Serial.printf("[%lu] timestamp: %lu ms | SD latency: %lu us\n", count, currentMillis, latency);
    }
  }
}