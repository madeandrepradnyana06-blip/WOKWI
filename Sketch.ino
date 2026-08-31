#include "DHT.h"

#define DHTPIN 2
#define DHTTYPE DHT22

int greenLED = 8;   // LED Hijau (bawah)
int yellowLED = 9;  // LED Kuning (tengah)
int redLED = 10;    // LED Merah (atas)

DHT dht(DHTPIN, DHTTYPE);

void setup() {
  Serial.begin(9600);
  dht.begin();

  pinMode(greenLED, OUTPUT);
  pinMode(yellowLED, OUTPUT);
  pinMode(redLED, OUTPUT);
}

void loop() {
  float temp = dht.readTemperature();

  // Cek apakah pembacaan gagal
  if (isnan(temp)) {
    Serial.println("Gagal membaca sensor DHT22!");
    delay(2000);
    return;
  }

  Serial.print("Temperature: ");
  Serial.print(temp);
  Serial.println(" C");

  // Matikan semua LED dulu
  digitalWrite(greenLED, LOW);
  digitalWrite(yellowLED, LOW);
  digitalWrite(redLED, LOW);

  // Logika indikator suhu
  if (temp < 25) {
    digitalWrite(greenLED, HIGH);     // Hijau = Dingin
  }
  else if (temp <= 30) {
    digitalWrite(yellowLED, HIGH);    // Kuning = Sedang
  }
  else {
    digitalWrite(redLED, HIGH);       // Merah = Panas
  }

  delay(2000);
}
