#include <Servo.h>
Servo myservo;

//motor driver pins
int in1 = 4;
int in2 = 13;
int in3 = 17;
int in4 = 19;
int ena1 = 22;
int ena2 = 23;

//ultrasonic sensor
int trigPin = 33;  //output
int echoPin = 34;  //input

//servo
int servoPin = 18;

//distance
long distance, leftDistance, rightDistance;

void setup() {
  pinMode(in1, OUTPUT);
  pinMode(in2, OUTPUT);
  pinMode(in3, OUTPUT);
  pinMode(in4, OUTPUT);
  ledcAttach(ena1, 500, 8);
  ledcAttach(ena2, 500, 8);

  pinMode(trigPin, OUTPUT);
  pinMode(echoPin, INPUT);

  myservo.attach(servoPin);

  Serial.begin(9600);
}

void right() {
  digitalWrite(in1, HIGH);
  digitalWrite(in2, LOW);
  digitalWrite(in3, LOW);
  digitalWrite(in4, HIGH);
  ledcWrite(ena1, 225);
  ledcWrite(ena2, 225);
}

void left() {
  digitalWrite(in1, LOW);
  digitalWrite(in2, HIGH);
  digitalWrite(in3, HIGH);
  digitalWrite(in4, LOW);
  ledcWrite(ena1, 225);
  ledcWrite(ena2, 225);
}

void forward() {
  digitalWrite(in1, HIGH);
  digitalWrite(in2, LOW);
  digitalWrite(in3, HIGH);
  digitalWrite(in4, LOW);
  ledcWrite(ena1, 255);
  ledcWrite(ena2, 255);
}

void backward() {
  digitalWrite(in1, LOW);
  digitalWrite(in2, HIGH);
  digitalWrite(in3, LOW);
  digitalWrite(in4, HIGH);
  ledcWrite(ena1, 225);
  ledcWrite(ena2, 225);
}

void stop() {
  digitalWrite(in1, LOW);
  digitalWrite(in2, LOW);
  digitalWrite(in3, LOW);
  digitalWrite(in4, LOW);
  ledcWrite(ena1, 0);
  ledcWrite(ena2, 0);
}

long getDistance() {

  long duration;

  digitalWrite(trigPin, LOW);
  delayMicroseconds(2);

  digitalWrite(trigPin, HIGH);
  delayMicroseconds(10);

  digitalWrite(trigPin, LOW);

  duration = pulseIn(echoPin, HIGH, 30000UL);

  if (duration == 0) {
    return 0;
  }

  return duration * 0.0343 / 2;
}

void loop() {

  myservo.write(90);
  delay(1000);
  distance = getDistance();

  //forward
  if (distance > 20) {
    forward();
  }

  if (distance < 20) {
    stop();
    myservo.write(120);
    delay(1000);
    leftDistance = getDistance();
    myservo.write(40);
    delay(1000);
    rightDistance = getDistance();
    myservo.write(90);

    //both side distance < 20/blocked
    if (rightDistance < 20 && leftDistance < 20) {
      backward();
      delay(1000);
      stop();
    }

    //left
    if (leftDistance > rightDistance) {
      left();
      delay(100);
      forward();
    }

    //right
    if (rightDistance > leftDistance) {
      right();
      delay(100);
      forward();
    }
  }
}
