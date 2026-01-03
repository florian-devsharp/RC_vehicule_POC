#include <Arduino.h>
#include <Servo.h>

Servo servo;

const int SERVO_PIN  = 3;
const int X_PIN      = A4;
const int Y_PIN      = A3;
const int ENABLE_PIN = 5;   // PWM
const int DIRA_PIN   = 6;
const int DIRB_PIN   = 7;

void setup() {
  servo.attach(SERVO_PIN);
  servo.write(0);

  pinMode(ENABLE_PIN, OUTPUT);
  pinMode(DIRA_PIN, OUTPUT);
  pinMode(DIRB_PIN, OUTPUT);
}

void loop() {
  int posX = map(analogRead(X_PIN), 0, 1023, 0, 180);
  servo.write(posX);

  int yValue = analogRead(Y_PIN);

  int speed = 0;

  // Zone morte autour du centre
  if (yValue > 550) {
    digitalWrite(DIRA_PIN, HIGH);
    digitalWrite(DIRB_PIN, LOW);
    speed = map(yValue, 550, 1023, 0, 255);
  }
  else if (yValue < 470) {
    digitalWrite(DIRA_PIN, LOW);
    digitalWrite(DIRB_PIN, HIGH);
    speed = map(yValue, 470, 0, 0, 255);
  }
  else {
    speed = 0; // arrêt moteur
  }

  analogWrite(ENABLE_PIN, speed);
  delay(10);
}
