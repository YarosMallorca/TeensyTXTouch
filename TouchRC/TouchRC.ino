#include "PulsePosition.h"

#define PPM_PIN 23
#define MAX_CHANNELS 16
#define SERIAL_BAUD 115200

// Touch pins
#define THROTTLE_PIN A1
#define ROLL_L_PIN   A2
#define ROLL_R_PIN   A3
#define PITCH_B_PIN  A4
#define PITCH_F_PIN  A5
#define YAW_L_PIN    3
#define YAW_R_PIN    4

// Tuning
#define TOUCH_DEADZONE 1200
#define TOUCH_MAX      7500
#define SMOOTHING      0.85

PulsePositionOutput ppmOut;

// Smoothed channel values
float ch1 = 1500; // Roll
float ch2 = 1500; // Pitch
float ch3 = 1000; // Throttle
float ch4 = 1500; // Yaw

unsigned long lastPrint = 0;

void setup() {
  Serial.begin(SERIAL_BAUD);
  ppmOut.begin(PPM_PIN);

  // Initialize all channels
  for (int i = 0; i < MAX_CHANNELS; i++) {
    ppmOut.write(i + 1, 1500);
  }

  ppmOut.write(3, 1000); // Throttle low
}

int touchToRange(int raw, int outMin, int outMax) {
  if (raw < TOUCH_DEADZONE) return outMin;
  if (raw > TOUCH_MAX) raw = TOUCH_MAX;
  return map(raw, TOUCH_DEADZONE, TOUCH_MAX, outMin, outMax);
}

void loop() {
  // ---- READ TOUCH SENSORS ----
  int tThrottle = touchRead(THROTTLE_PIN);
  int tRollL    = touchRead(ROLL_L_PIN);
  int tRollR    = touchRead(ROLL_R_PIN);
  int tPitchB   = touchRead(PITCH_B_PIN);
  int tPitchF   = touchRead(PITCH_F_PIN);
  int tYawL     = touchRead(YAW_L_PIN);
  int tYawR     = touchRead(YAW_R_PIN);

  // ---- SERIAL DEBUG ----
  if (millis() - lastPrint > 100) {
    lastPrint = millis();
    Serial.print("T:");
    Serial.print(tThrottle);
    Serial.print(" RL:");
    Serial.print(tRollL);
    Serial.print(" RR:");
    Serial.print(tRollR);
    Serial.print(" PB:");
    Serial.print(tPitchB);
    Serial.print(" PF:");
    Serial.print(tPitchF);
    Serial.print(" YL:");
    Serial.print(tYawL);
    Serial.print(" YR:");
    Serial.println(tYawR);
  }

  // ---- TARGET CHANNEL VALUES ----

  // Throttle (CH3)
  int targetCh3 = touchToRange(tThrottle, 1000, 2000);

  // Roll (CH1)
  int rollLeft  = touchToRange(tRollL, 1500, 1000);
  int rollRight = touchToRange(tRollR, 1500, 2000);
  int targetCh1 = rollLeft + (rollRight - 1500);

  // Pitch (CH2)
  int pitchBack = touchToRange(tPitchB, 1500, 1000);
  int pitchFwd  = touchToRange(tPitchF, 1500, 2000);
  int targetCh2 = pitchBack + (pitchFwd - 1500);

  // Yaw (CH4)
  int yawLeft   = touchToRange(tYawL, 1500, 1000);
  int yawRight  = touchToRange(tYawR, 1500, 2000);
  int targetCh4 = yawLeft + (yawRight - 1500);

  // Clamp safety
  targetCh1 = constrain(targetCh1, 1000, 2000);
  targetCh2 = constrain(targetCh2, 1000, 2000);
  targetCh4 = constrain(targetCh4, 1000, 2000);

  // ---- SMOOTHING ----
  ch1 = ch1 * SMOOTHING + targetCh1 * (1.0 - SMOOTHING);
  ch2 = ch2 * SMOOTHING + targetCh2 * (1.0 - SMOOTHING);
  ch3 = ch3 * SMOOTHING + targetCh3 * (1.0 - SMOOTHING);
  ch4 = ch4 * SMOOTHING + targetCh4 * (1.0 - SMOOTHING);

  // ---- WRITE PPM ----
  ppmOut.write(1, (int)ch1); // Roll
  ppmOut.write(2, (int)ch2); // Pitch
  ppmOut.write(3, (int)ch3); // Throttle
  ppmOut.write(4, (int)ch4); // Yaw

  // AUX channels neutral
  for (int i = 5; i <= MAX_CHANNELS; i++) {
    ppmOut.write(i, 1500);
  }

  delay(20); // ~50 Hz
}
