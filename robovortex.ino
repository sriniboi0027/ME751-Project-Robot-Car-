#include <Arduino.h>
#include "BluetoothSerial.h"

BluetoothSerial SerialBT;   // Bluetooth communication object

// ===== COMMAND DEFINITIONS =====
#define FORWARD 'F'
#define BACKWARD 'B'
#define LEFT 'L'
#define RIGHT 'R'
#define STOP_CMD 'X'

#define MOTOR_C_CW 'C'
#define MOTOR_C_CCW 'T'
#define MOTOR_C_STOP 'S'

#define SPEED_BOOST 'A'
#define SPEED_NORMAL 'P'
#define MOTOR_C_BOOST 'H'
#define MOTOR_C_NORMAL 'N'

// ====== MOTOR PINS ======
const int motorA_IN1 = 19;
const int motorA_IN2 = 21;
const int motorA_ENA = 33;

const int motorB_IN3 = 5;
const int motorB_IN4 = 18;
const int motorB_ENB = 32;

const int motorC_IN5 = 25;
const int motorC_IN6 = 26;
const int motorC_ENC = 27;

// ===== SPEED SETTINGS =====
int normalSpeed = 150;
int boostedSpeed = 255;

int normalSpeed_c = 100;
int boostedSpeed_c = 255;

int currentSpeed = 150;
int currentSpeed_c = 100;

// =====================================================
//                    SETUP
// =====================================================
void setup() {
  Serial.begin(9600);
  SerialBT.begin("RoboVortex-Bot");  // Bluetooth device name

  Serial.println("Bluetooth Ready...");
  Serial.println("Pair with: RoboVortex-Bot");
  Serial.println("Start sending commands.");

  // Motor pin setup
  pinMode(motorA_IN1, OUTPUT);
  pinMode(motorA_IN2, OUTPUT);
  pinMode(motorA_ENA, OUTPUT);

  pinMode(motorB_IN3, OUTPUT);
  pinMode(motorB_IN4, OUTPUT);
  pinMode(motorB_ENB, OUTPUT);

  pinMode(motorC_IN5, OUTPUT);
  pinMode(motorC_IN6, OUTPUT);
  pinMode(motorC_ENC, OUTPUT);

  stopMotors();
  analogWrite(motorA_ENA, currentSpeed);
  analogWrite(motorB_ENB, currentSpeed);
  analogWrite(motorC_ENC, currentSpeed_c);
}

// =====================================================
//                       LOOP
// =====================================================
void loop() {
  if (SerialBT.available()) {
    char cmd = SerialBT.read();
    executeCommand(cmd);
  }
}

// =====================================================
//              COMMAND HANDLER
// =====================================================
void executeCommand(char cmd) {
  SerialBT.print("Received: ");
  SerialBT.println(cmd);

  switch (cmd) {

    case FORWARD:
      moveForward();
      break;

    case BACKWARD:
      moveBackward();
      break;

    case LEFT:
      turnLeft();
      break;

    case RIGHT:
      turnRight();
      break;

    case STOP_CMD:
      stopMotors();
      break;

    // -------- Motor C Controls ----------
    case MOTOR_C_CW:
      motorClockwise();
      break;

    case MOTOR_C_CCW:
      motorAntiClockwise();
      break;

    case MOTOR_C_STOP:
      stopMotorC();
      break;

    // -------- Speed Controls ----------
    case SPEED_BOOST:
      setMotorSpeed(boostedSpeed);
      break;

    case SPEED_NORMAL:
      setMotorSpeed(normalSpeed);
      break;

    case MOTOR_C_BOOST:
      setMotorSpeed_c(boostedSpeed_c);
      break;

    case MOTOR_C_NORMAL:
      setMotorSpeed_c(normalSpeed_c);
      break;

    default:
      SerialBT.println("Unknown Command");
      break;
  }
}

// =====================================================
//            ORIGINAL MOTOR FUNCTIONS
// =====================================================
void moveForward() {
  digitalWrite(motorA_IN1, HIGH);
  digitalWrite(motorA_IN2, LOW);
  digitalWrite(motorB_IN3, HIGH);
  digitalWrite(motorB_IN4, LOW);
}

void moveBackward() {
  digitalWrite(motorA_IN1, LOW);
  digitalWrite(motorA_IN2, HIGH);
  digitalWrite(motorB_IN3, LOW);
  digitalWrite(motorB_IN4, HIGH);
}

void turnLeft() {
  digitalWrite(motorA_IN1, LOW);
  digitalWrite(motorA_IN2, HIGH);
  digitalWrite(motorB_IN3, HIGH);
  digitalWrite(motorB_IN4, LOW);
}

void turnRight() {
  digitalWrite(motorA_IN1, HIGH);
  digitalWrite(motorA_IN2, LOW);
  digitalWrite(motorB_IN3, LOW);
  digitalWrite(motorB_IN4, HIGH);
}

void stopMotors() {
  digitalWrite(motorA_IN1, LOW);
  digitalWrite(motorA_IN2, LOW);
  digitalWrite(motorB_IN3, LOW);
  digitalWrite(motorB_IN4, LOW);
}

void motorClockwise() {
  digitalWrite(motorC_IN5, HIGH);
  digitalWrite(motorC_IN6, LOW);
}

void motorAntiClockwise() {
  digitalWrite(motorC_IN5, LOW);
  digitalWrite(motorC_IN6, HIGH);
}

void stopMotorC() {
  digitalWrite(motorC_IN5, LOW);
  digitalWrite(motorC_IN6, LOW);
}

void setMotorSpeed(int speed) {
  analogWrite(motorA_ENA, speed);
  analogWrite(motorB_ENB, speed);
  currentSpeed = speed;

  SerialBT.print("Motor A & B Speed: ");
  SerialBT.println(speed);
}

void setMotorSpeed_c(int speed) {
  analogWrite(motorC_ENC, speed);
  currentSpeed_c = speed;

  SerialBT.print("Motor C Speed: ");
  SerialBT.println(speed);
}
