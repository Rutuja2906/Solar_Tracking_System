/*
  Solar Tracking System using Arduino, LDR Sensors and Servo Motor

  Hardware:
  - Arduino Uno/Nano
  - 2 x LDR sensors
  - 2 x 10 kOhm resistors
  - Servo motor

  LDR Left  -> A0
  LDR Right -> A1
  Servo     -> Digital Pin 9
*/

#include <Servo.h>

Servo solarServo;

const int ldrLeftPin = A0;
const int ldrRightPin = A1;
const int servoPin = 9;

int servoPosition = 90;

// Difference between the two LDR readings that is ignored
// to prevent continuous small servo movements.
const int tolerance = 30;

void setup()
{
  Serial.begin(9600);

  solarServo.attach(servoPin);
  solarServo.write(servoPosition);

  delay(1000);
}

void loop()
{
  int leftLDR = analogRead(ldrLeftPin);
  int rightLDR = analogRead(ldrRightPin);

  int difference = leftLDR - rightLDR;

  Serial.print("Left LDR: ");
  Serial.print(leftLDR);

  Serial.print(" | Right LDR: ");
  Serial.print(rightLDR);

  Serial.print(" | Servo Position: ");
  Serial.println(servoPosition);

  // If both LDRs receive approximately the same amount of light,
  // the solar panel is considered aligned with the light source.
  if (abs(difference) <= tolerance)
  {
    // Keep the servo at the current position.
  }
  else if (leftLDR > rightLDR)
  {
    // Move the panel towards the left LDR.
    servoPosition++;
  }
  else
  {
    // Move the panel towards the right LDR.
    servoPosition--;
  }

  servoPosition = constrain(servoPosition, 0, 180);

  solarServo.write(servoPosition);

  delay(50);
}
