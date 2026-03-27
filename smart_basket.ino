#include <Wire.h>
#include <LiquidCrystal_I2C.h>
#include <Servo.h>

LiquidCrystal_I2C lcd(0x27, 16, 2);
Servo lidServo;

// Pins
const int trigPin   = 10;
const int echoPin   = 11;
const int servoPin  = 9;
const int greenLED  = 4;
const int redLED    = 5;
const int buzzer    = 8;

// Servo angles
const int lidClosed = 90;
const int lidOpen   = 0;

// Distance to open
const int openDistance = 15;

long duration;
int distance;

int readDistanceCm() {
  digitalWrite(trigPin, LOW);
  delayMicroseconds(2);

  digitalWrite(trigPin, HIGH);
  delayMicroseconds(10);
  digitalWrite(trigPin, LOW);

  duration = pulseIn(echoPin, HIGH, 30000);

  if (duration == 0) {
    return 999;
  }

  return duration * 0.034 / 2;
}

void setup() {
  pinMode(trigPin, OUTPUT);
  pinMode(echoPin, INPUT);

  pinMode(greenLED, OUTPUT);
  pinMode(redLED, OUTPUT);
  pinMode(buzzer, OUTPUT);

  lidServo.attach(servoPin);
  lidServo.write(lidClosed);

  digitalWrite(greenLED, LOW);
  digitalWrite(redLED, HIGH);
  digitalWrite(buzzer, LOW);

  lcd.init();
  lcd.backlight();

  lcd.setCursor(0, 0);
  lcd.print("SMART BASKET");
  lcd.setCursor(0, 1);
  lcd.print("Starting...");
  delay(2000);
  lcd.clear();
}

void loop() {
  distance = readDistanceCm();

  if (distance > 0 && distance <= openDistance) {
    lidServo.write(lidOpen);

    digitalWrite(greenLED, HIGH);
    digitalWrite(redLED, LOW);

    digitalWrite(buzzer, HIGH);
    delay(200);
    digitalWrite(buzzer, LOW);

    lcd.clear();
    lcd.setCursor(0, 0);
    lcd.print("Trash Detected");
    lcd.setCursor(0, 1);
    lcd.print("Opening Lid");
    delay(3000);

    lidServo.write(lidClosed);
    digitalWrite(greenLED, LOW);
    digitalWrite(redLED, HIGH);

    lcd.clear();
    lcd.setCursor(0, 0);
    lcd.print("Lid Closed");
    lcd.setCursor(0, 1);
    lcd.print("Waiting...");
    delay(500);
  } else {
    lidServo.write(lidClosed);

    digitalWrite(greenLED, LOW);
    digitalWrite(redLED, HIGH);
    digitalWrite(buzzer, LOW);

    lcd.setCursor(0, 0);
    lcd.print("Distance:       ");
    lcd.setCursor(10, 0);
    if (distance == 999) {
      lcd.print("-- ");
    } else {
      lcd.print(distance);
      lcd.print("cm");
    }

    lcd.setCursor(0, 1);
    lcd.print("Waiting...      ");
  }

  delay(150);
}
