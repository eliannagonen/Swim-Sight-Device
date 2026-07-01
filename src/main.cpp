#include <Arduino.h>

const int TRIG = 4;
const int ECHO = 3;

const int NUM_SAMPLES = 5;
float samples[NUM_SAMPLES];

float getDistance() {
  digitalWrite(TRIG, LOW);
  delayMicroseconds(2);

  digitalWrite(TRIG, HIGH);
  delayMicroseconds(20);
  digitalWrite(TRIG, LOW);

  long duration = pulseIn(ECHO, HIGH, 30000);

  if (duration == 0)
    return -1;   // No echo

  return duration * 0.0343 / 2.0;
}

float median(float arr[], int n) {
  float temp[n];

  for (int i = 0; i < n; i++)
    temp[i] = arr[i];

  // Simple bubble sort
  for (int i = 0; i < n - 1; i++) {
    for (int j = 0; j < n - i - 1; j++) {
      if (temp[j] > temp[j + 1]) {
        float t = temp[j];
        temp[j] = temp[j + 1];
        temp[j + 1] = t;
      }
    }
  }

  return temp[n / 2];
}

void setup() {
  Serial.begin(115200);

  pinMode(TRIG, OUTPUT);
  pinMode(ECHO, INPUT);
}

void loop() {

  for (int i = 0; i < NUM_SAMPLES; i++) {
    samples[i] = getDistance();
    delay(20);
  }

  int validCount = 0;
  float validSamples[NUM_SAMPLES];

  for (int i = 0; i < NUM_SAMPLES; i++) {
    if (samples[i] > 0) {
      validSamples[validCount++] = samples[i];
    }
  }

  if (validCount < 3) {
    Serial.println("No reliable measurement");
    delay(100);
    return;
  }

  float distance = median(validSamples, validCount);

  if (distance < 20) {
    Serial.println("Object too close (<20 cm)");
  }
  else if (distance > 450) {
    Serial.println("Object too far (>450 cm)");
  }
  else {
    Serial.print("Distance: ");
    Serial.print(distance, 1);
    Serial.println(" cm");
  }

  delay(100);
}