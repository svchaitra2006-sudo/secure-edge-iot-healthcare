#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>
#include "model.h"

#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 64
#define ALERT_LED 2

Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, -1);

// Sample physiological readings: {HR, SpO2, Temp}
float testSamples[][3] = {
  {74.0, 98.2, 36.6},  // Normal
  {82.5, 97.4, 36.8},  // Normal
  {132.0, 88.5, 38.7}, // Anomaly
  {76.0, 98.0, 36.5},  // Normal
  {46.0, 90.1, 36.2}   // Anomaly
};
int numSamples = 5;
int idx = 0;

void setup() {
  Serial.begin(115200);
  pinMode(ALERT_LED, OUTPUT);

  if (!display.begin(SSD1306_SWITCHCAPVCC, 0x3C)) {
    Serial.println("SSD1306 allocation failed");
    for (;;);
  }
  display.clearDisplay();
  display.setTextSize(1);
  display.setTextColor(SSD1306_WHITE);
  display.setCursor(0, 0);
  display.println("Edge AI Healthcare");
  display.println("Initializing...");
  display.display();
  delay(1500);
}

void loop() {
  float hr = testSamples[idx][0];
  float spo2 = testSamples[idx][1];
  float temp = testSamples[idx][2];

  // Measure Edge inference latency in microseconds
  unsigned long tStart = micros();
  int pred = predict_anomaly(hr, spo2, temp);
  unsigned long tEnd = micros();
  unsigned long latencyUs = tEnd - tStart;

  // Simulated payload sizes (bytes)
  int rawCloudBytes = 128; // full window JSON
  int edgeAlertBytes = (pred == 1) ? 36 : 0; // send only on anomaly

  digitalWrite(ALERT_LED, pred == 1 ? HIGH : LOW);

  // Print benchmark CSV line to Serial Monitor
  Serial.print("Sample:"); Serial.print(idx);
  Serial.print(",HR:"); Serial.print(hr);
  Serial.print(",SpO2:"); Serial.print(spo2);
  Serial.print(",Temp:"); Serial.print(temp);
  Serial.print(",Pred:"); Serial.print(pred == 1 ? "ANOMALY" : "NORMAL");
  Serial.print(",Latency_us:"); Serial.print(latencyUs);
  Serial.print(",CloudBytes:"); Serial.print(rawCloudBytes);
  Serial.print(",EdgeBytes:"); Serial.println(edgeAlertBytes);

  // Update OLED
  display.clearDisplay();
  display.setCursor(0, 0);
  display.print("HR: "); display.print(hr, 1); display.println(" bpm");
  display.print("SpO2: "); display.print(spo2, 1); display.println(" %");
  display.print("Temp: "); display.print(temp, 1); display.println(" C");
  display.println("----------------");
  display.print("Status: "); display.println(pred == 1 ? "ANOMALY!" : "NORMAL");
  display.print("Infer: "); display.print(latencyUs); display.println(" us");
  display.print("Saved: "); display.print(rawCloudBytes - edgeAlertBytes); display.println(" B");
  display.display();

  idx = (idx + 1) % numSamples;
  delay(2500);
}
