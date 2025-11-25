#include <WiFi.h>
#include "DHT.h"


const char* ssid = "GEDUNG B - WPA";
const char* password = "123123123";


#define DHTPIN 26        
#define DHTTYPE DHT22

#define RAIN_ANALOG 33  
#define RAIN_DIGITAL 25  

DHT dht(DHTPIN, DHTTYPE);

void setup() {
  Serial.begin(115200);

 
  dht.begin();
  delay(1000);


  Serial.print("Menghubungkan ke WiFi: ");
  Serial.println(ssid);

  WiFi.begin(ssid, password);
  int retry = 0;

  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
    retry++;
    if (retry > 20) {   
      Serial.println("\nGagal terhubung! Melanjutkan tanpa WiFi.");
      break;
    }
  }

  if (WiFi.status() == WL_CONNECTED) {
    Serial.println("\nWiFi Terhubung!");
    Serial.print("IP: ");
    Serial.println(WiFi.localIP());
  }
}

void loop() {

  float suhu = dht.readTemperature();
  float kelembaban = dht.readHumidity();


  if (isnan(suhu) || isnan(kelembaban)) {
    Serial.println("Gagal membaca DHT22!");
  } else {
    Serial.print("Suhu: ");
    Serial.print(suhu);
    Serial.print(" °C   |   Kelembapan: ");
    Serial.print(kelembaban);
    Serial.println(" %");
  }

  int rainAnalog = analogRead(RAIN_ANALOG);   
  int rainDigital = digitalRead(RAIN_DIGITAL); 

  Serial.print("Sensor Hujan (Analog): ");
  Serial.print(rainAnalog);

  Serial.print("   |   Sensor Hujan (Digital): ");
  Serial.print(rainDigital == 0 ? "HUJAN" : "Kering");

  if (rainAnalog < 1500) {
    Serial.println("   → Kondisi: Hujan Lebat");
  } else if (rainAnalog < 3000) {
    Serial.println("   → Kondisi: Gerimis");
  } else {
    Serial.println("   → Kondisi: Kering");
  }

  Serial.println("--------------------------------------");

  delay(2000); 
}