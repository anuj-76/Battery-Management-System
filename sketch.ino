// 3S Li-ion Battery Monitoring System (Wokwi simulation, ESP32)
#include <Wire.h>
#include <LiquidCrystal_I2C.h>
#include <math.h>
#include <WiFi.h>
#include <PubSubClient.h>
#include "bms.h"

const int CELL_PIN[3] = {34, 35, 32};
const int CUR_PIN = 33, TEMP_PIN = 39;
const int RELAY = 26, BUZZER = 25, LED_OK = 18, LED_FAULT = 19;

LiquidCrystal_I2C lcd(0x27, 16, 2);
const int BAL_PIN[3] = {4, 16, 17};
const char* TOPIC = "anuj76/pce-bms-7q4x/data";  // change to your own unique name
WiFiClient net;
PubSubClient mqtt(net);
unsigned long lastTry = 0;

// Protection keeps running even if the broker is unreachable.
void keepConnected() {
  if (WiFi.status() != WL_CONNECTED || mqtt.connected()) return;
  if (millis() - lastTry < 10000) return;
  lastTry = millis();
  char id[24];
  snprintf(id, 24, "bms-%08x", (unsigned)esp_random());
  mqtt.connect(id);
}
float soc;
int faults = 0;
unsigned long last;

float readAvg(int pin) {
  long s = 0;
  for (int i = 0; i < 16; i++) s += analogRead(pin);
  return s / 16.0f;
}
// Potentiometers stand in for cell voltage (2.5-4.5 V) and current (-5 to +5 A).
float readCell(int i) { return 2.5f + readAvg(CELL_PIN[i]) / 4095.0f * 2.0f; }
float readCurrent()   { return readAvg(CUR_PIN) / 4095.0f * 10.0f - 5.0f; }
float readTemp() {
  float raw = constrain(readAvg(TEMP_PIN), 1.0f, 4094.0f);
  return 1.0f / (log(1.0f / (4095.0f / raw - 1.0f)) / 3950.0f + 1.0f / 298.15f) - 273.15f;
}

void setup() {
  Serial.begin(115200);
  pinMode(RELAY, OUTPUT); pinMode(BUZZER, OUTPUT);
  pinMode(LED_OK, OUTPUT); pinMode(LED_FAULT, OUTPUT);
  for (int i = 0; i < 3; i++) pinMode(BAL_PIN[i], OUTPUT);
  WiFi.begin("Wokwi-GUEST", "", 6);
  mqtt.setServer("broker.hivemq.com", 1883);
  mqtt.setSocketTimeout(2);
  lcd.init(); lcd.backlight();
  soc = socFromVoltage((readCell(0) + readCell(1) + readCell(2)) / 3);
  last = millis();
  Serial.println("time_s,c1,c2,c3,current_A,temp_C,soc,faults");
}

void loop() {
  float c[3] = {readCell(0), readCell(1), readCell(2)};
  float amps = readCurrent(), t = readTemp();
  unsigned long now = millis();
  float dt = (now - last) / 1000.0f;
  last = now;

  faults = updateFaults(faults, c, amps, t);
  // With the relay open no current flows, so SoC is not counted.
  if (!faults) soc = countCoulombs(soc, amps, dt);

  digitalWrite(RELAY, !faults);
  digitalWrite(LED_OK, !faults);
  digitalWrite(LED_FAULT, faults != 0);
  if (faults) tone(BUZZER, 2000); else noTone(BUZZER);

  int bal = balanceMask(c, faults);
  for (int i = 0; i < 3; i++) digitalWrite(BAL_PIN[i], (bal >> i) & 1);

  keepConnected();
  mqtt.loop();
  if (mqtt.connected()) {
    char js[160];
    snprintf(js, sizeof js, "{\"c\":[%.2f,%.2f,%.2f],\"i\":%.2f,\"t\":%.1f,\"soc\":%.1f,\"f\":%d,\"b\":%d}",
             c[0], c[1], c[2], amps, t, soc, faults, bal);
    mqtt.publish(TOPIC, js);
  }

  char a[17], b[17];
  snprintf(a, 17, "%.2f %.2f %.2f   ", c[0], c[1], c[2]);
  if (faults)
    snprintf(b, 17, "FAULT %s%s%s%s      ", faults & F_OV ? "OV " : "", faults & F_UV ? "UV " : "",
             faults & F_OT ? "OT " : "", faults & F_OC ? "OC" : "");
  else
    snprintf(b, 17, "SoC%3.0f%% %2.0fC %.1fA  ", soc, t, amps);
  lcd.setCursor(0, 0); lcd.print(a);
  lcd.setCursor(0, 1); lcd.print(b);

  Serial.printf("%.1f,%.2f,%.2f,%.2f,%.2f,%.1f,%.1f,%d\n", now / 1000.0f, c[0], c[1], c[2], amps, t, soc, faults);
  delay(500);
}
