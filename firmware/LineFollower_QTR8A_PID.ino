/*
  =============================================================================
  DK Circuit V2 Pro - High Performance PID Line Follower Robot
  Microcontroller: Arduino Nano (ATmega328P)
  Motor Driver   : TB6612FNG Dual H-Bridge
  Sensor Array   : Pololu QTR-8A (8 Analog Reflectance Sensors on A0..A7)
  =============================================================================
*/

// ======================== PIN DEFINITIONS ========================
// --- TB6612FNG Motor Driver Pins ---
const int PIN_PWMA  = 5;   // Motor A (Left) Speed PWM
const int PIN_AIN1  = 4;   // Motor A Direction 1
const int PIN_AIN2  = 7;   // Motor A Direction 2
const int PIN_PWMB  = 6;   // Motor B (Right) Speed PWM
const int PIN_BIN1  = 9;   // Motor B Direction 1
const int PIN_BIN2  = 10;  // Motor B Direction 2
const int PIN_STBY  = 8;   // Standby (HIGH = Enable Driver)

// --- User Interface & Feedback ---
const int PIN_BUTTON = 2;  // Tactile Push Button (Active LOW with internal pullup)
const int PIN_BUZZER = 11; // Active Buzzer (HIGH = BEEP)
const int PIN_LED    = 13; // On-board Status LED

// --- Pololu QTR-8A Sensor Analog Pins ---
const int SENSOR_PINS[8] = {A0, A1, A2, A3, A4, A5, A6, A7};

// ======================== PID TUNING PARAMETERS ========================
// Base Speed (0 - 255)
const int BASE_SPEED = 180;
const int MAX_SPEED  = 255;

// PID Gains (Tune these for your specific robot chassis and track)
float Kp = 0.045;
float Ki = 0.0001;
float Kd = 0.35;

int lastError = 0;
long integral = 0;

// Calibration min and max values for each of the 8 sensors
int sensorMin[8] = {1023, 1023, 1023, 1023, 1023, 1023, 1023, 1023};
int sensorMax[8] = {0, 0, 0, 0, 0, 0, 0, 0};

// ======================== MOTOR FUNCTIONS ========================
void setMotorSpeeds(int leftSpeed, int rightSpeed) {
  // Constrain to valid PWM ranges
  leftSpeed  = constrain(leftSpeed, -MAX_SPEED, MAX_SPEED);
  rightSpeed = constrain(rightSpeed, -MAX_SPEED, MAX_SPEED);

  // Left Motor (Motor A)
  if (leftSpeed >= 0) {
    digitalWrite(PIN_AIN1, HIGH);
    digitalWrite(PIN_AIN2, LOW);
    analogWrite(PIN_PWMA, leftSpeed);
  } else {
    digitalWrite(PIN_AIN1, LOW);
    digitalWrite(PIN_AIN2, HIGH);
    analogWrite(PIN_PWMA, -leftSpeed);
  }

  // Right Motor (Motor B)
  if (rightSpeed >= 0) {
    digitalWrite(PIN_BIN1, HIGH);
    digitalWrite(PIN_BIN2, LOW);
    analogWrite(PIN_PWMB, rightSpeed);
  } else {
    digitalWrite(PIN_BIN1, LOW);
    digitalWrite(PIN_BIN2, HIGH);
    analogWrite(PIN_PWMB, -rightSpeed);
  }
}

void stopMotors() {
  analogWrite(PIN_PWMA, 0);
  analogWrite(PIN_PWMB, 0);
  digitalWrite(PIN_AIN1, LOW);
  digitalWrite(PIN_AIN2, LOW);
  digitalWrite(PIN_BIN1, LOW);
  digitalWrite(PIN_BIN2, LOW);
}

// ======================== SENSOR READING & POSITION ========================
// Returns weighted line position from 0 to 7000 (3500 is center)
int readLinePosition() {
  long weightedSum = 0;
  long totalValue  = 0;
  bool onLine      = false;

  for (int i = 0; i < 8; i++) {
    int raw = analogRead(SENSOR_PINS[i]);

    // Calibrate reading between 0 and 1000
    int calibrated = map(raw, sensorMin[i], sensorMax[i], 0, 1000);
    calibrated = constrain(calibrated, 0, 1000);

    // Invert if line is black on white surface (higher values = line)
    // If white line on black surface, keep calibrated as is
    int sensorValue = 1000 - calibrated; // Black line detection

    // Threshold check (above 200 means sensor sees line)
    if (sensorValue > 200) {
      onLine = true;
    }

    weightedSum += (long)sensorValue * (i * 1000);
    totalValue  += sensorValue;
  }

  // If lost the line, return previous side error
  if (!onLine || totalValue == 0) {
    if (lastError < 0) return 0;       // Lost to the left
    else return 7000;                  // Lost to the right
  }

  return (int)(weightedSum / totalValue);
}

// ======================== CALIBRATION ROUTINE ========================
void calibrateSensors() {
  digitalWrite(PIN_LED, HIGH);
  digitalWrite(PIN_BUZZER, HIGH);
  delay(100);
  digitalWrite(PIN_BUZZER, LOW);

  // Sweep robot over the line manually or let it pivot for 4 seconds
  unsigned long startTime = millis();
  while (millis() - startTime < 4000) {
    for (int i = 0; i < 8; i++) {
      int val = analogRead(SENSOR_PINS[i]);
      if (val < sensorMin[i]) sensorMin[i] = val;
      if (val > sensorMax[i]) sensorMax[i] = val;
    }
    delay(5);
  }

  // Done calibration beep: 2 short beeps
  digitalWrite(PIN_LED, LOW);
  for (int k = 0; k < 2; k++) {
    digitalWrite(PIN_BUZZER, HIGH);
    delay(80);
    digitalWrite(PIN_BUZZER, LOW);
    delay(80);
  }
}

// ======================== SETUP ========================
void setup() {
  // Motor driver pin modes
  pinMode(PIN_PWMA, OUTPUT);
  pinMode(PIN_AIN1, OUTPUT);
  pinMode(PIN_AIN2, OUTPUT);
  pinMode(PIN_PWMB, OUTPUT);
  pinMode(PIN_BIN1, OUTPUT);
  pinMode(PIN_BIN2, OUTPUT);
  pinMode(PIN_STBY, OUTPUT);

  // Enable TB6612FNG Driver
  digitalWrite(PIN_STBY, HIGH);

  // UI pins
  pinMode(PIN_BUTTON, INPUT_PULLUP);
  pinMode(PIN_BUZZER, OUTPUT);
  pinMode(PIN_LED, OUTPUT);

  stopMotors();

  // Wait for button press to start calibration
  while (digitalRead(PIN_BUTTON) == HIGH) {
    // Idle blink
    digitalWrite(PIN_LED, (millis() / 500) % 2);
  }
  delay(200); // debounce

  calibrateSensors();

  // Wait for second button press to start running the track
  while (digitalRead(PIN_BUTTON) == HIGH) {
    // Fast blink waiting for start
    digitalWrite(PIN_LED, (millis() / 150) % 2);
  }
  delay(200);

  // Countdown tone before race start!
  for (int j = 0; j < 3; j++) {
    digitalWrite(PIN_BUZZER, HIGH);
    delay(100);
    digitalWrite(PIN_BUZZER, LOW);
    delay(100);
  }
  digitalWrite(PIN_BUZZER, HIGH);
  delay(400);
  digitalWrite(PIN_BUZZER, LOW);

  digitalWrite(PIN_LED, HIGH);
}

// ======================== MAIN PID LOOP ========================
void loop() {
  // Center position is 3500 (between sensor 3 and 4)
  int position = readLinePosition();
  int error = position - 3500;

  // PID calculations
  integral += error;
  integral = constrain(integral, -10000, 10000); // Anti-windup clamp
  int derivative = error - lastError;
  lastError = error;

  int motorCorrection = (int)(Kp * error + Ki * integral + Kd * derivative);

  int leftMotorSpeed  = BASE_SPEED + motorCorrection;
  int rightMotorSpeed = BASE_SPEED - motorCorrection;

  setMotorSpeeds(leftMotorSpeed, rightMotorSpeed);
}
