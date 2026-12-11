
#include <ESP8266WiFi.h>
#include <Servo.h>
#include <KiwisIoT.h>

// ---------------- WiFi SETTINGS ----------------
const char* WIFI_SSID = "wifiname";
const char* WIFI_PASSWORD = "wifipassword";

// Enter your KiwisIoT Dashboard ID here
const char* DASHBOARD_ID = "dash_ID";

// KiwisIoT object
KiwisIoT kiwisiot(WIFI_SSID, WIFI_PASSWORD, DASHBOARD_ID);

// ---------------- PIN SETTINGS ----------------
#define IR_ENTRY     D1
#define IR_EXIT      D2
#define SERVO_PIN    D5
#define RED_LED      D6
#define GREEN_LED    D7
#define BUZZER       D0

// ---------------- SENSOR SETTINGS ----------------
// Common IR modules: LOW = detected, HIGH = clear
#define IR_ACTIVE LOW

// ---------------- SERVO SETTINGS ----------------
#define BARRIER_OPEN_ANGLE    0
#define BARRIER_CLOSED_ANGLE  90

Servo barrierServo;

// ---------------- SYSTEM VARIABLES ----------------
bool crossingActive = false;
bool exitSensorTriggered = false;
bool barrierClosed = false;

unsigned long lastCloudSend = 0;
unsigned long lastBuzzerToggle = 0;

const unsigned long CLOUD_INTERVAL = 2000;
const unsigned long BUZZER_INTERVAL = 500;

// ---------------- SENSOR FUNCTION ----------------
bool isTrainDetected(int pin) {
  return digitalRead(pin) == IR_ACTIVE;
}

// ---------------- BARRIER CONTROL ----------------
void closeBarrier() {
  if (!barrierClosed) {
    barrierServo.write(BARRIER_CLOSED_ANGLE);
    barrierClosed = true;

    Serial.println("Barrier CLOSED");
  }
}

void openBarrier() {
  if (barrierClosed) {
    barrierServo.write(BARRIER_OPEN_ANGLE);
    barrierClosed = false;

    Serial.println("Barrier OPEN");
  }
}

// ---------------- INDICATOR CONTROL ----------------
void updateIndicators() {
  if (barrierClosed) {
    digitalWrite(RED_LED, HIGH);
    digitalWrite(GREEN_LED, LOW);
  } else {
    digitalWrite(RED_LED, LOW);
    digitalWrite(GREEN_LED, HIGH);
  }
}

// ---------------- BUZZER CONTROL ----------------
void updateBuzzer() {
  if (crossingActive) {
    if (millis() - lastBuzzerToggle >= BUZZER_INTERVAL) {
      lastBuzzerToggle = millis();
      digitalWrite(BUZZER, !digitalRead(BUZZER));
    }
  } else {
    digitalWrite(BUZZER, LOW);
  }
}

// ---------------- KIWISIOT DATA ----------------
void sendToKiwisIoT(bool trainDetected, bool warning) {
  // Channel 0: Train Detection (0 = No, 1 = Yes)
  // Channel 1: Crossing Status (0 = Open, 1 = Closed)
  // Channel 2: Barrier Status (0 = Open, 1 = Closed)
  // Channel 3: Warning Status (0 = Normal, 1 = Warning)

  kiwisiot.send("0", trainDetected ? 1 : 0);
  kiwisiot.send("1", crossingActive ? 1 : 0);
  kiwisiot.send("2", barrierClosed ? 1 : 0);
  kiwisiot.send("3", warning ? 1 : 0);

  Serial.println("Data sent to KiwisIoT");
}

// ---------------- SETUP ----------------
void setup() {
  Serial.begin(115200);

  pinMode(IR_ENTRY, INPUT);
  pinMode(IR_EXIT, INPUT);

  pinMode(RED_LED, OUTPUT);
  pinMode(GREEN_LED, OUTPUT);
  pinMode(BUZZER, OUTPUT);

  digitalWrite(RED_LED, LOW);
  digitalWrite(GREEN_LED, HIGH);
  digitalWrite(BUZZER, LOW);

  barrierServo.attach(SERVO_PIN);
  barrierServo.write(BARRIER_OPEN_ANGLE);

  barrierClosed = false;

  Serial.println();
  Serial.println("SMART RAILWAY CROSSING MONITORING");
  Serial.println("--------------------------------");

  // Start KiwisIoT connection
  kiwisiot.begin();

  Serial.println("System Ready");
  Serial.println("Barrier OPEN");
}

// ---------------- MAIN LOOP ----------------
void loop() {
  // Maintain KiwisIoT connection
  kiwisiot.run();

  bool entryDetected = isTrainDetected(IR_ENTRY);
  bool exitDetected = isTrainDetected(IR_EXIT);

  // STEP 1: Train detected at entry sensor
  if (entryDetected && !crossingActive) {
    crossingActive = true;
    exitSensorTriggered = false;

    Serial.println("Train detected at ENTRY sensor");
    Serial.println("Closing railway barrier...");

    closeBarrier();
  }

  // STEP 2: Wait for train to reach exit sensor
  if (crossingActive && exitDetected) {
    if (!exitSensorTriggered) {
      Serial.println("Train detected at EXIT sensor");
    }

    exitSensorTriggered = true;
  }

  // STEP 3: Reopen only after the exit sensor has detected
  // the train and both sensors are clear.
  if (crossingActive &&
      exitSensorTriggered &&
      !entryDetected &&
      !exitDetected) {

    Serial.println("Train has passed both sensors");
    Serial.println("Opening railway barrier...");

    openBarrier();

    crossingActive = false;
    exitSensorTriggered = false;

    Serial.println("Crossing is now OPEN");
  }

  // Update LEDs and buzzer
  updateIndicators();
  updateBuzzer();

  // Send sensor and crossing status to KiwisIoT
  if (millis() - lastCloudSend >= CLOUD_INTERVAL) {
    lastCloudSend = millis();

    bool trainDetected = entryDetected || exitDetected;

    sendToKiwisIoT(trainDetected, crossingActive);
  }

  // Serial Monitor
  static unsigned long lastPrint = 0;

  if (millis() - lastPrint >= 1000) {
    lastPrint = millis();

    Serial.println();
    Serial.println("----- RAILWAY STATUS -----");

    Serial.print("Entry Sensor: ");
    Serial.println(entryDetected ? "TRAIN DETECTED" : "CLEAR");

    Serial.print("Exit Sensor: ");
    Serial.println(exitDetected ? "TRAIN DETECTED" : "CLEAR");

    Serial.print("Barrier: ");
    Serial.println(barrierClosed ? "CLOSED" : "OPEN");

    Serial.print("Crossing: ");
    Serial.println(crossingActive ? "WARNING" : "NORMAL");

    Serial.println("--------------------------");
  }

  delay(10);
}
