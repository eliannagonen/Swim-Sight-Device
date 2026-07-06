#include <Arduino.h>
#include <Wire.h>
#include <Adafruit_DRV2605.h>

Adafruit_DRV2605 drv;

const int TRIG = 4;
const int ECHO = 3;

const float TRIGGER_DISTANCE = 30.0;
const float TOO_CLOSE = 20.0;
const float TOO_FAR = 450.0;

const unsigned long READ_INTERVAL = 1000;   // normal (idle) read interval
const unsigned long VIBE_CHECK_INTERVAL = 200;  // check distance more often while vibrating

unsigned long lastReadTime = 0;

float readDistance() {
  digitalWrite(TRIG, LOW);
  delayMicroseconds(2);

  digitalWrite(TRIG, HIGH);
  delayMicroseconds(20);
  digitalWrite(TRIG, LOW);

  long duration = pulseIn(ECHO, HIGH, 30000);

  if (duration == 0)
    return -1;

  return duration * 0.0343 / 2.0;
}

void buzz() {
  drv.setWaveform(0, 100);  // Strong Buzz - 100%
  drv.setWaveform(1, 0);
  drv.go();
}

// Vibrates repeatedly until distance reads >= TRIGGER_DISTANCE
void vibrateUntilClear() {
  while (true) {
    buzz();

    unsigned long buzzStart = millis();
    while (millis() - buzzStart < VIBE_CHECK_INTERVAL) {
      // let the buzz play out a bit before re-triggering
    }

    float distance = readDistance();

    if (distance < 0) {
      Serial.println("No echo received (still vibrating)");
      continue;
    }

    Serial.print("Distance: ");
    Serial.print(distance, 1);
    Serial.println(" cm");

    if (distance >= TRIGGER_DISTANCE) {
      Serial.println("Clear - stopping vibration");
      drv.stop();
      return;
    }
  }
}

void setup() {
  Serial.begin(115200);

  pinMode(TRIG, OUTPUT);
  pinMode(ECHO, INPUT);

  Wire.begin(5, 6);

  delay(1000);
  Serial.println("Initializing...");

  if (!drv.begin()) {
    Serial.println("Couldn't find DRV2605L");
    while (1);
  }

  Serial.println("DRV2605L found");
  drv.selectLibrary(1);
  drv.useERM();
  drv.setMode(DRV2605_MODE_INTTRIG);

  Serial.println("Done");
}

void loop() {
  unsigned long now = millis();

  if (now - lastReadTime < READ_INTERVAL) {
    return;
  }
  lastReadTime = now;

  float distance = readDistance();

  if (distance < 0) {
    Serial.println("No echo received");
    return;
  }

  if (distance < TOO_CLOSE) {
    Serial.println("Object too close (<20 cm)");
    return;
  }

  if (distance > TOO_FAR) {
    Serial.println("Object too far (>450 cm)");
    return;
  }

  Serial.print("Distance: ");
  Serial.print(distance, 1);
  Serial.println(" cm");

  if (distance < TRIGGER_DISTANCE) {
    Serial.println("Too close - vibrating");
    vibrateUntilClear();
  }
}