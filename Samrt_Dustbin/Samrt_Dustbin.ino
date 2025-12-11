#include <Servo.h>

Servo lidServo;

// Define pins for Ultrasonic Sensor
const int trigPin = 9;
const int echoPin = 10;

// Servo pin
const int servoPin = 6;

// Distance threshold (in cm)
const int openDistance = 20;  

// Servo angles
const int closedPos = 0;   // adjust based on your servo/lid position
const int openPos = 90;    // adjust based on your servo/lid position

// Timer for auto-close
unsigned long lastDetectTime = 0;
const unsigned long holdTime = 3000; // 3 seconds

void setup() {
  pinMode(trigPin, OUTPUT);
  pinMode(echoPin, INPUT);
  lidServo.attach(servoPin);
  lidServo.write(closedPos);  // start closed
  Serial.begin(9600);
}

long getDistance() {
  digitalWrite(trigPin, LOW);
  delayMicroseconds(2);

  digitalWrite(trigPin, HIGH);
  delayMicroseconds(10);
  digitalWrite(trigPin, LOW);

  long duration = pulseIn(echoPin, HIGH);
  long distance = duration * 0.034 / 2;  // convert to cm
  return distance;
}

void loop() {
  long distance = getDistance();
  Serial.print("Distance: ");
  Serial.println(distance);

  if (distance > 0 && distance < openDistance) {
    // Person detected → open lid
    lidServo.write(openPos);
    lastDetectTime = millis();  // reset timer
  } 
  else {
    // If no detection for more than holdTime → close lid
    if (millis() - lastDetectTime > holdTime) {
      lidServo.write(closedPos);
    }
  }

  delay(100); // small delay for stability
}
