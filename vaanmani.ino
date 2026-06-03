#include <Servo.h>

Servo leftArm;
Servo rightArm;
Servo headServo;   // NEW head servo

// Motor Pins
int IN1 = 7;
int IN2 = 8;
int IN3 = 4;
int IN4 = 13;

// PWM Pins for speed control
int ENA = 5;
int ENB = 6;

// Ultrasonic Pins
int trigPin = 2;
int echoPin = 3;

// LEDs
int blueLED = 9;
int yellowLED = 10;
int redLED = 11;

// Buzzer
int buzzer = 12;

// MQ135
int gasSensor = A0;

long duration;
int distance;
int gasValue;

void setup() {
  Serial.begin(9600);

  // Motors
  pinMode(IN1, OUTPUT);
  pinMode(IN2, OUTPUT);
  pinMode(IN3, OUTPUT);
  pinMode(IN4, OUTPUT);

  // PWM pins for speed
  pinMode(ENA, OUTPUT);
  pinMode(ENB, OUTPUT);

  // Ultrasonic
  pinMode(trigPin, OUTPUT);
  pinMode(echoPin, INPUT);

  // LEDs
  pinMode(blueLED, OUTPUT);
  pinMode(yellowLED, OUTPUT);
  pinMode(redLED, OUTPUT);

  // Buzzer
  pinMode(buzzer, OUTPUT);

  // Servos
  leftArm.attach(5);
  rightArm.attach(6);
  headServo.attach(A1);   // Head servo on A1

  leftArm.write(0);
  rightArm.write(0);
  headServo.write(90);    // Center head
}

void loop() {
  distance = measureDistance();

  // ---- OBSTACLE AVOIDANCE WITH HEAD SCAN ----
  if (distance < 20) {
    stopMotors();
    delay(300);

    // Look Right
    headServo.write(30);
    delay(400);
    int rightDistance = measureDistance();

    // Look Left
    headServo.write(150);
    delay(400);
    int leftDistance = measureDistance();

    // Center head again
    headServo.write(90);
    delay(200);

    if (rightDistance > leftDistance) {
      turnRight();
    } else {
      turnLeft();
    }

    delay(500);

  } else {
    moveForward();
  }

  // ---- GAS SENSOR ----
  gasValue = analogRead(gasSensor);
  Serial.println(gasValue);

  // ---- AIR QUALITY LOGIC ----
  if (gasValue < 250) {                 // SAFE
    blueOn();
    leftArm.write(0);
    rightArm.write(0);
    noTone(buzzer);
  } else if (gasValue >= 250 && gasValue < 450) {   // MODERATE
    yellowBlink();
    leftArm.write(30);
    rightArm.write(30);
    noTone(buzzer);
  } else {                                // DANGEROUS
    redBlinkFast();
    leftArm.write(90);
    right