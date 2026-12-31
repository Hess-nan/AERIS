#include <Arduino.h>
#include <SensirionI2CSen5x.h>
#include <MQUnifiedsensor.h>
#include <Wire.h>
#include <hitungISPU.h>

// Konfigurasi sensor Sen54
#define SDA_PIN 21
#define SCL_PIN 22
SensirionI2CSen5x sen54;

// Konfigurasi sensor MQ135
#define placa "ESP32" // Nama microcontroler
#define Voltage_Resolution 3.3 
#define pin 34
#define type "MQ-135"
#define ADC_Bit_Resolution 12
#define RatioMQ135CleanAir 3.6 // rasio resistansi sensor terhadap resistansi referensi di udara bersih untuk proses kalibrasi.

/// Parameters to model temperature and humidity dependence
#define CORA 0.00035
#define CORB 0.02718
#define CORC 1.39538
#define CORD 0.0018

MQUnifiedsensor MQ135(
  placa,
  Voltage_Resolution,
  ADC_Bit_Resolution,
  pin,
  type
);

float getCorrectionFactor(float t, float h) {
  return CORA * t * t - CORB * t + CORC - (h - 33.0) * CORD;
}



void setup() {
  Serial.begin(115200);

  // setup sensor sen54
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

  MQ135.setRegressionMethod(1);
  /*
  Exponential regression:
  GAS      | a      | b
  CO2      | 110.47 | -2.862
  */
  MQ135.setA(110.47);
  MQ135.setB(-2.862);
  MQ135.setR0(3.86018237); // didapat dari hasil kalibrasi
  MQ135.init();

  Serial.println("MQ135 siap mengukur");
}

void loop() {
  // Pegambilan data SN54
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

  // Pengambilan data MQ135
  float cFactor = getCorrectionFactor(temperature, humidity);
  MQ135.update();
  float eCO2 = MQ135.readSensor(false, cFactor);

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

  // Menampilkan eCO2
  Serial.print("eCO2: ");
  Serial.print(eCO2);
  Serial.println(" PPM");

  // Menampilkan ISPU
  Serial.print("ISPU: ");
  Serial.println(hitungISPU(pm25));


  // Menampilkan kategori ISPU
  Serial.print("Kategori ISPU: ");
  Serial.print( ispuFinal(hitungISPU(pm25)));
  Serial.println(" PPM");

  Serial.println("-------------------");

  
}