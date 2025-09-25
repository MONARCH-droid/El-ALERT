#include <Servo.h>

// Ultrasonic pins
const int trig = 12;
const int echo = 13;

// LED pins
const int leds[] = {10, 9, 8, 7, 6, 5, 4};
const int ledCount = 7;

// Servo
Servo myservo;
int pos = 0;        // current servo angle
int stepDir = 1;    // sweep direction: 1 = forward, -1 = backward

// Variables
long duration = 0;
int distance = 0;
const int threshold = 50; // stop if object is closer than 50 cm

void setup() {
  // Ultrasonic setup
  pinMode(trig, OUTPUT);
  pinMode(echo, INPUT);

  // LED setup
  for (int i = 0; i < ledCount; i++) {
    pinMode(leds[i], OUTPUT);
  }

  // Servo on unused pin 11
  myservo.attach(11);

  // Serial monitor
  Serial.begin(9600);
}

void loop() {
  // Measure distance
  distance = getDistance();

  // Debug print
  Serial.print("Angle: ");
  Serial.print(pos);
  Serial.print("° | Distance: ");
  Serial.print(distance);
  Serial.println(" cm");

  // Update LEDs
  updateLEDs(distance);

  // Servo control
  if (distance > 0 && distance <= threshold) {
    // Object detected → pause servo at current angle
    delay(200);
  } else {
    // Sweep motion
    pos += stepDir;
    myservo.write(pos);

    // Reverse direction at ends
    if (pos >= 180 || pos <= 0) {
      stepDir = -stepDir;
    }

    delay(15); // smooth motion
  }
}

// Function to measure distance in cm
int getDistance() {
  digitalWrite(trig, LOW);
  delayMicroseconds(2);
  digitalWrite(trig, HIGH);
  delayMicroseconds(10);
  digitalWrite(trig, LOW);

  duration = pulseIn(echo, HIGH, 20000UL); // timeout 20ms
  if (duration == 0) return -1; // no echo received

  return duration * 0.034 / 2; // convert to cm
}

// Function to update LEDs like a bar graph
void updateLEDs(int dist) {
  for (int i = 0; i < ledCount; i++) {
    if (dist > 0 && dist <= (7 * (i + 1))) {
      digitalWrite(leds[i], HIGH);
    } else {
      digitalWrite(leds[i], LOW);
    }
  }
}