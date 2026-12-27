#include <Arduino.h>
#include <SensirionI2CSen5x.h>
#include <Wire.h>

#define SDA_PIN 21
#define SCL_PIN 22

SensirionI2CSen5x sen54;

void setup() {
  Serial.begin(115200);
  Wire.begin(SDA_PIN, SCL_PIN);
  sen54.begin(Wire);

  // reset sensor
  uint16_t error = sen54.deviceReset();
  if (error){
    Serial.print("Sensor reset gagal");
    return;
  } 

  // Mulai pengukuran
  error = sen54.startMeasurement();
  if (error){
    Serial.print("Gagal memulai pengukuran");
    return;
  }

  Serial.println("Sen54 siap mengukur");
}

void loop() {
  uint16_t error;
  
  float pm1, pm25, pm4, pm10;
  float humidity, temperature;
  float voc, nox;

  // membaca hasil pengukuran 
  error = sen54.readMeasuredValues(pm1, pm25, pm4, pm10, humidity, temperature, voc, nox);

  if (error) {
    Serial.println("Gagal membaca sensor!");
    return;
  }

  // Menampilkan PM2.5
  Serial.print("PM2.5: ");
  Serial.print(pm25);
  Serial.println(" ug/m3");

  // Menampilkan PM10
  Serial.print("PM10: ");
  Serial.print(pm10);
  Serial.println(" ug/m3");


  // Menampilkan suhu
  Serial.print("Temperature: ");
  Serial.print(temperature);
  Serial.println(" C");

  // Menampilkan kelembapan
  Serial.print("Humidity: ");
  Serial.print(humidity);
  Serial.println(" %");

  Serial.println("-------------------");
}