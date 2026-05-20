
#define ENA 5
#define IN1 8
#define IN2 9

#define ENB 6
#define IN3 10
#define IN4 11

#define Trig 2
#define Echo 4

#define Buzzer 3

// Speed
int motorSpeed = 100;

void playBuzzer() {

  tone(Buzzer, 1000);
}

void stopBuzzer() {

  noTone(Buzzer);
}

// Move Forward
void moveForward() {

  digitalWrite(IN1, HIGH);
  digitalWrite(IN2, LOW);

  digitalWrite(IN3, HIGH);
  digitalWrite(IN4, LOW);

  analogWrite(ENA, motorSpeed);
  analogWrite(ENB, motorSpeed);
}

// Move Backward
void moveBackward() {

  digitalWrite(IN1, LOW);
  digitalWrite(IN2, HIGH);

  digitalWrite(IN3, LOW);
  digitalWrite(IN4, HIGH);

  analogWrite(ENA, motorSpeed);
  analogWrite(ENB, motorSpeed);
}

// Turn Right
void turnRight() {

  // Left motor forward
  digitalWrite(IN1, HIGH);
  digitalWrite(IN2, LOW);

  // Right motor stop
  digitalWrite(IN3, LOW);
  digitalWrite(IN4, LOW);

  analogWrite(ENA, motorSpeed);
  analogWrite(ENB, 0);
}

// Stop Motors
void stopMotors() {

  analogWrite(ENA, 0);
  analogWrite(ENB, 0);
}

void setup() {

  Serial.begin(9600);

  pinMode(ENA, OUTPUT);
  pinMode(IN1, OUTPUT);
  pinMode(IN2, OUTPUT);

  pinMode(ENB, OUTPUT);
  pinMode(IN3, OUTPUT);
  pinMode(IN4, OUTPUT);

  pinMode(Trig, OUTPUT);
  pinMode(Echo, INPUT);

  pinMode(Buzzer, OUTPUT);
}

void loop() {

  long duration;
  float distance;

  // Trigger Ultrasonic
  digitalWrite(Trig, LOW);
  delayMicroseconds(5);

  digitalWrite(Trig, HIGH);
  delayMicroseconds(10);

  digitalWrite(Trig, LOW);

  duration = pulseIn(Echo, HIGH, 30000);

  if(duration == 0) {

    Serial.println("No Echo");

    stopMotors();
    stopBuzzer();

    return;
  }

  // Calculate Distance
  distance = duration * 0.0343 / 2;

  Serial.print("Distance: ");
  Serial.print(distance);
  Serial.println(" cm");

  // CASE 1: Very Close Obstacle
  if(distance < 5) {

    Serial.println("Reverse");

    playBuzzer();

    moveBackward();

    delay(500);
  }

  // CASE 2: Obstacle Ahead
  else if(distance < 10) {

    Serial.println("Turning Right");

    stopBuzzer();

    turnRight();
  }

  // CASE 3: Path Clear
  else {

    Serial.println("Moving Forward");

    stopBuzzer();

    moveForward();
  }

  delay(100);
}