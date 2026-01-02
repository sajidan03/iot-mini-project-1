#include <Arduino.h>
#include <Wire.h>
#include <Adafruit_SSD1306.h>

#define TRIG 22
#define ECHO 21
#define LED 12
#define RELAY 25

#define SDA_PIN 33
#define SCL_PIN 32

Adafruit_SSD1306 oled(128, 64, &Wire, -1);

void setup() {
  Serial.begin(115200);

  Wire.begin(SDA_PIN, SCL_PIN);

  if (!oled.begin(SSD1306_SWITCHCAPVCC, 0x3C)) {
    Serial.println("OLED tidak ditemukan");
    while (true);
  }

  pinMode(TRIG, OUTPUT);
  pinMode(ECHO, INPUT);
  pinMode(LED, OUTPUT);
  pinMode(RELAY, OUTPUT);

  digitalWrite(TRIG, LOW);
}

void loop() {
  digitalWrite(TRIG, LOW);
  delayMicroseconds(2);
  digitalWrite(TRIG, HIGH);
  delayMicroseconds(10);
  digitalWrite(TRIG, LOW);

  long durasi = pulseIn(ECHO, HIGH, 30000);
  float jarak = durasi * 0.034 / 2;

  if (jarak < 15) {
    oled.println("Monitor Jarak");
      Serial.print("Jarak: ");
      Serial.print(jarak);
      Serial.println(" cm");
      oled.clearDisplay();
      oled.setTextSize(1);
      oled.setTextColor(SSD1306_WHITE);
      oled.setCursor(0, 0);
      oled.print("Jarak: ");
      oled.print(jarak);
      oled.println(" cm");
    digitalWrite(LED, HIGH);
    digitalWrite(RELAY, HIGH);
  } else {
    digitalWrite(LED, LOW);
    digitalWrite(RELAY, LOW);
  }

  oled.display();
  delay(500);
}
