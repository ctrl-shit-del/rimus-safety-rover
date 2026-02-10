#include <Servo.h>

Servo radar;

#define SERVO_PIN 9

uint16_t distance_cm = 0;
int angle = 0;

bool readTFMini(uint16_t &dist) {
  static uint8_t frame[9];

  if (Serial2.available() < 9) return false;

  while (Serial2.available() >= 9) {
    if (Serial2.read() == 0x59 && Serial2.read() == 0x59) {
      frame[0] = 0x59;
      frame[1] = 0x59;

      for (int i = 2; i < 9; i++) frame[i] = Serial2.read();

      uint8_t checksum = 0;
      for (int i = 0; i < 8; i++) checksum += frame[i];

      if (checksum == frame[8]) {
        dist = frame[2] | (frame[3] << 8);
        return true;
      }
    }
  }
  return false;
}

void setup() {
  Serial.begin(115200);     // UART0 → ESP8266
  Serial2.begin(115200);    // TFMini Plus
  radar.attach(SERVO_PIN);
}

void loop() {
  for (angle = 0; angle <= 180; angle += 3) {
    radar.write(angle);
    delay(25);

    if (readTFMini(distance_cm)) {
      Serial.print("{\"a\":");
      Serial.print(angle);
      Serial.print(",\"d\":");
      Serial.print(distance_cm);
      Serial.println("}");
    }
  }

  for (angle = 180; angle >= 0; angle -= 3) {
    radar.write(angle);
    delay(25);

    if (readTFMini(distance_cm)) {
      Serial.print("{\"a\":");
      Serial.print(angle);
      Serial.print(",\"d\":");
      Serial.print(distance_cm);
      Serial.println("}");
    }
  }
}
