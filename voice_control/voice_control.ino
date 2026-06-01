/**
 * Smart Wheelchair - Voice Control Module
 * Bachelor's Project
 *
 * Hardware: Arduino Uno/Mega + Elechouse Voice Recognition Module V3
 *
 * Voice Recognition Module wiring:
 *   VR Module TX  -> Arduino Pin 2 (RX)
 *   VR Module RX  -> Arduino Pin 3 (TX)
 *   VR Module VCC -> 5V
 *   VR Module GND -> GND
 *
 * Motor driver output pins:
 *   PIN_FORWARD  (4) -> Motor driver IN1/IN2 (forward direction)
 *   PIN_BACKWARD (5) -> Motor driver IN3/IN4 (backward direction)
 *   PIN_LEFT     (7) -> Motor driver left turn signal
 *   PIN_RIGHT    (9) -> Motor driver right turn signal
 *
 * Voice commands (record using Elechouse VR V3 utility):
 *   Record 0: "Forward"
 *   Record 1: "Backward"
 *   Record 2: "Left"
 *   Record 3: "Right"
 *   Record 4: "Stop"
 */

#include <SoftwareSerial.h>
#include "VoiceRecognitionV3.h"

// SoftwareSerial: pin 2 = RX (from VR TX), pin 3 = TX (to VR RX)
VR myVR(2, 3);

// Motor control output pins
#define PIN_FORWARD   4
#define PIN_BACKWARD  5
#define PIN_LEFT      7
#define PIN_RIGHT     9

// Voice command record indices (must match what was trained in VR module)
#define CMD_FORWARD   0
#define CMD_BACKWARD  1
#define CMD_LEFT      2
#define CMD_RIGHT     3
#define CMD_STOP      4

uint8_t buf[64];

// ─── Helpers ────────────────────────────────────────────────────────────────

void stopMotors() {
  digitalWrite(PIN_FORWARD,  LOW);
  digitalWrite(PIN_BACKWARD, LOW);
  digitalWrite(PIN_LEFT,     LOW);
  digitalWrite(PIN_RIGHT,    LOW);
}

void moveForward() {
  stopMotors();
  digitalWrite(PIN_FORWARD, HIGH);
}

void moveBackward() {
  stopMotors();
  digitalWrite(PIN_BACKWARD, HIGH);
}

void turnLeft() {
  stopMotors();
  digitalWrite(PIN_LEFT, HIGH);
}

void turnRight() {
  stopMotors();
  digitalWrite(PIN_RIGHT, HIGH);
}

// ─── Setup ──────────────────────────────────────────────────────────────────

void setup() {
  Serial.begin(115200);
  myVR.begin(9600);

  pinMode(PIN_FORWARD,  OUTPUT);
  pinMode(PIN_BACKWARD, OUTPUT);
  pinMode(PIN_LEFT,     OUTPUT);
  pinMode(PIN_RIGHT,    OUTPUT);

  stopMotors();

  Serial.println(F("Smart Wheelchair - Voice Control"));
  Serial.println(F("Initializing Voice Recognition Module..."));

  // Load trained voice records into the VR module's recognizer
  uint8_t cmds[] = { CMD_FORWARD, CMD_BACKWARD, CMD_LEFT, CMD_RIGHT, CMD_STOP };
  const char* labels[] = { "Forward", "Backward", "Left", "Right", "Stop" };

  for (uint8_t i = 0; i < 5; i++) {
    if (myVR.load(cmds[i]) >= 0) {
      Serial.print(F("  Loaded: "));
      Serial.println(labels[i]);
    } else {
      Serial.print(F("  ERROR loading: "));
      Serial.println(labels[i]);
    }
  }

  Serial.println(F("Ready. Listening for voice commands..."));
}

// ─── Main Loop ──────────────────────────────────────────────────────────────

void loop() {
  int ret = myVR.recognize(buf, 50);  // 50 ms timeout

  if (ret <= 0) return;  // nothing recognized

  uint8_t cmd = buf[1];  // buf[1] holds the recognized record index

  switch (cmd) {
    case CMD_FORWARD:
      moveForward();
      Serial.println(F("[Voice] Forward"));
      break;

    case CMD_BACKWARD:
      moveBackward();
      Serial.println(F("[Voice] Backward"));
      break;

    case CMD_LEFT:
      turnLeft();
      Serial.println(F("[Voice] Left"));
      break;

    case CMD_RIGHT:
      turnRight();
      Serial.println(F("[Voice] Right"));
      break;

    case CMD_STOP:
      stopMotors();
      Serial.println(F("[Voice] Stop"));
      break;

    default:
      Serial.print(F("[Voice] Unknown record index: "));
      Serial.println(cmd);
      break;
  }
}
