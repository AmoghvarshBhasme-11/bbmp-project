#include <ESP32Servo.h>

#define TRIG_PIN 5
#define ECHO_PIN 18
#define SERVO_PIN 13
#define PIR_PIN 27

Servo gateServo;

// Ultrasonic detection distance
const float DETECTION_DISTANCE_CM = 40.0;

// Timing
const unsigned long REQUIRED_STAY_TIME = 10000;   // 10 seconds
const unsigned long DOOR_OPEN_TIME = 5000;        // 5 seconds food dispense
const unsigned long COOLDOWN_TIME = 10000;        // 10 sec for testing

// PIR trigger memory time
const unsigned long PIR_MEMORY_TIME = 15000;      // remember PIR trigger for 15 sec

// Continuous servo values
const int SERVO_STOP = 90;
const int SERVO_CLOCKWISE = 60;
const int SERVO_ANTICLOCKWISE = 120;

// Door movement time
const unsigned long DOOR_ROTATE_TIME = 500;

unsigned long detectionStartTime = 0;
unsigned long cooldownStartTime = 0;
unsigned long lastPirTriggerTime = 0;

bool detectionTimerStarted = false;
bool cooldownActive = false;
bool foodDispensed = false;
bool pirTriggered = false;

void setup() {
  Serial.begin(115200);

  pinMode(TRIG_PIN, OUTPUT);
  pinMode(ECHO_PIN, INPUT);
  pinMode(PIR_PIN, INPUT);

  gateServo.attach(SERVO_PIN);
  gateServo.write(SERVO_STOP);

  Serial.println("PIR Trigger + Ultrasonic Confirmation Logic Started");
  Serial.println("Wait 30-60 sec after powering PIR for stable readings.");
}

void loop() {
  float distance = getDistance();
  int pirStatus = digitalRead(PIR_PIN);

  Serial.print("Distance: ");
  Serial.print(distance);
  Serial.print(" cm | PIR: ");
  Serial.print(pirStatus);

  if (pirStatus == HIGH) {
    pirTriggered = true;
    lastPirTriggerTime = millis();
  }

  if (pirTriggered && millis() - lastPirTriggerTime <= PIR_MEMORY_TIME) {
    Serial.println(" | PIR memory active");
  } else {
    pirTriggered = false;
    Serial.println(" | PIR memory inactive");
  }

  if (cooldownActive) {
    if (millis() - cooldownStartTime >= COOLDOWN_TIME) {
      cooldownActive = false;
      foodDispensed = false;
      detectionTimerStarted = false;
      pirTriggered = false;
      Serial.println("Cooldown finished. System ready again.");
    } else {
      Serial.println("Cooldown active. Door will not open.");
      delay(1000);
      return;
    }
  }

  bool ultrasonicDetected = distance > 0 && distance <= DETECTION_DISTANCE_CM;

  if (pirTriggered && ultrasonicDetected) {
    if (!detectionTimerStarted) {
      detectionStartTime = millis();
      detectionTimerStarted = true;
      Serial.println("PIR triggered and object near. Starting 10 sec ultrasonic confirmation.");
    }

    unsigned long stayedTime = millis() - detectionStartTime;

    Serial.print("Object stayed near for: ");
    Serial.print(stayedTime / 1000);
    Serial.println(" sec");

    if (stayedTime >= REQUIRED_STAY_TIME && !foodDispensed) {
      Serial.println("Object confirmed for 10 sec. Opening door.");

      openAndCloseDoor();

      foodDispensed = true;
      cooldownActive = true;
      cooldownStartTime = millis();

      detectionTimerStarted = false;
      pirTriggered = false;

      Serial.println("Door cycle finished. Cooldown started.");
    }
  }
  else {
    detectionTimerStarted = false;

    if (!pirTriggered && !ultrasonicDetected) {
      Serial.println("No PIR trigger and no nearby object.");
    }
    else if (!pirTriggered) {
      Serial.println("Object near, but PIR was not triggered recently.");
    }
    else if (!ultrasonicDetected) {
      Serial.println("PIR triggered, but object is not near ultrasonic range.");
    }
  }

  delay(500);
}

float getDistance() {
  digitalWrite(TRIG_PIN, LOW);
  delayMicroseconds(2);

  digitalWrite(TRIG_PIN, HIGH);
  delayMicroseconds(10);
  digitalWrite(TRIG_PIN, LOW);

  long duration = pulseIn(ECHO_PIN, HIGH, 30000);

  if (duration == 0) {
    return -1;
  }

  float distance = duration * 0.0343 / 2;
  return distance;
}

void openAndCloseDoor() {
  gateServo.write(SERVO_CLOCKWISE);
  delay(DOOR_ROTATE_TIME);

  gateServo.write(SERVO_STOP);
  Serial.println("Door open. Dispensing.");
  delay(DOOR_OPEN_TIME);

  gateServo.write(SERVO_ANTICLOCKWISE);
  delay(DOOR_ROTATE_TIME);

  gateServo.write(SERVO_STOP);
  Serial.println("Door closed.");
}
