
#include <Servo.h>

#define TRIG_PIN 9
#define ECHO_PIN 10
#define SERVO_PIN 6

Servo dustbinServo;

int openAngle = 60;
int closeAngle = 0;
int distance;

void setup() {
  Serial.begin(9600);

  pinMode(TRIG_PIN, OUTPUT);
  pinMode(ECHO_PIN, INPUT);

  dustbinServo.attach(SERVO_PIN);
  dustbinServo.write(closeAngle);
}

int getDistance() {
  digitalWrite(TRIG_PIN, LOW);
  delayMicroseconds(2);

  digitalWrite(TRIG_PIN, HIGH);
  delayMicroseconds(10);
  digitalWrite(TRIG_PIN, LOW);

  long duration = pulseIn(ECHO_PIN, HIGH, 30000);

  if (duration == 0) return 0;

  return duration * 0.034 / 2;
}

// Slow servo movement
void moveServo(int startAngle, int endAngle) {

  if (startAngle < endAngle) {
    for (int angle = startAngle; angle <= endAngle; angle++) {
      dustbinServo.write(angle);
      delay(20);
    }
  }
  else {
    for (int angle = startAngle; angle >= endAngle; angle--) {
      dustbinServo.write(angle);
      delay(20);
    }
  }
}

void loop() {

  distance = getDistance();

  Serial.print("Distance: ");
  Serial.println(distance);

  if (distance > 0 && distance <= 15) {

    // Slowly open
    moveServo(closeAngle, openAngle);

    delay(3000);

    // Slowly close
    moveServo(openAngle, closeAngle);

    delay(500);
  }

  delay(100);
}
