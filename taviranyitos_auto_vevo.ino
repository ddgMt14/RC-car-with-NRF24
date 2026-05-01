#include <SPI.h>
#include "RF24.h"

RF24 radio(7, 8);
byte addresses[][6] = { "0" };

struct Data_Package {
  int x;
  int y;
};
Data_Package data;

// Motorvezérlő lábai - teljesen mentesítve az SPI/Rádió vonalaktól
#define ENA 5
#define IN1 2
#define IN2 3
#define IN3 4
#define IN4 A0  // <--- Áttéve egy biztonságos analóg lábra!
#define ENB 6

void setup() {
  Serial.begin(115200);
  delay(1000);

  pinMode(ENA, OUTPUT);
  pinMode(IN1, OUTPUT);
  pinMode(IN2, OUTPUT);
  pinMode(IN3, OUTPUT);
  pinMode(IN4, OUTPUT);
  pinMode(ENB, OUTPUT);

  radio.begin();

  // Hardveres kapcsolat ellenőrzése
  if (radio.isChipConnected()) {
    Serial.println("nRF24 hardver OK!");
  } else {
    Serial.println("HIBA: Az Arduino nem latja az nRF chipet!");
  }

  radio.setChannel(115);
  radio.setPALevel(RF24_PA_MIN);
  radio.setDataRate(RF24_250KBPS);
  radio.openReadingPipe(1, addresses[0]);
  radio.startListening();

  data.x = 512;
  data.y = 512;
}

void loop() {
  if (radio.available()) {
    while (radio.available()) {
      radio.read(&data, sizeof(data));
    }

    Serial.print("Bekerkezett X: ");
    Serial.print(data.x);
    Serial.print(" | Bekerkezett Y: ");
    Serial.println(data.y);
  }

  int joyX = map(data.x, 0, 1023, -255, 255);
  int joyY = map(data.y, 0, 1023, -255, 255);

  if (abs(joyX) < 20) joyX = 0;
  if (abs(joyY) < 20) joyY = 0;

  int motorRight = joyY + joyX;
  int motorLeft = joyY - joyX;

  motorLeft = constrain(motorLeft, -255, 255);
  motorRight = constrain(motorRight, -255, 255);

  if (motorLeft > 0) {
    digitalWrite(IN1, HIGH);
    digitalWrite(IN2, LOW);
  } else if (motorLeft < 0) {
    digitalWrite(IN1, LOW);
    digitalWrite(IN2, HIGH);
  } else {
    digitalWrite(IN1, LOW);
    digitalWrite(IN2, LOW);
  }
  analogWrite(ENA, abs(motorLeft));

  if (motorRight > 0) {
    digitalWrite(IN3, HIGH);
    digitalWrite(IN4, LOW);
  } else if (motorRight < 0) {
    digitalWrite(IN3, LOW);
    digitalWrite(IN4, HIGH);
  } else {
    digitalWrite(IN3, LOW);
    digitalWrite(IN4, LOW);
  }
  analogWrite(ENB, abs(motorRight));
}