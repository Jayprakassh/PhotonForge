`#include <Servo.h>

Servo servoEl;   // pin 9 → elevation
Servo servoAz;   // pin 10 → azimuth

int elAngle = 90;
int azAngle = 90;

int threshold = 10;   // ignore noise
int stepSize = 2;     // movement speed

void setup() {
  Serial.begin(9600);

  servoEl.attach(9);
  servoAz.attach(10);

  servoEl.write(90);
  servoAz.write(90);
}

void loop() {

  // ---------------- AZIMUTH (A1 - A2) ----------------
  int diffAz = analogRead(A1) - analogRead(A2);

  if (abs(diffAz) > threshold) {
    if (diffAz > 0) azAngle += stepSize;
    else azAngle -= stepSize;
  }

  // ---------------- ELEVATION (A3 - A4) ----------------
  int diffEl = analogRead(A3) - analogRead(A4);

  if (abs(diffEl) > threshold) {
    if (diffEl > 0) elAngle += stepSize;
    else elAngle -= stepSize;
  }

  // ---------------- LIMITS ----------------
  azAngle = constrain(azAngle, 0, 180);
  elAngle = constrain(elAngle, 0, 180);

  // ---------------- WRITE ----------------
  servoAz.write(azAngle);
  servoEl.write(elAngle);

  // ---------------- DEBUG ----------------
  Serial.print("AZ:");
  Serial.print(azAngle);
  Serial.print(" EL:");
  Serial.println(elAngle);

  delay(20);
}`