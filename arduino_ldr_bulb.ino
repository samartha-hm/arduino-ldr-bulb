/*
 * Automatic LED / DC Bulb Controller (Analog AO + 10s ON / 10s OFF in Dark)
 * Hardware: Arduino Uno + 4-pin LDR Sensor Module (AO -> A0) + IRFZ44N MOSFET (G -> D7)
 *
 * Behavior:
 *   - When DARK:     LED/Bulb cycles 10 seconds ON, then 10 seconds OFF, repeating.
 *   - When NOT DARK: LED/Bulb stays OFF immediately.
 *   - Uses non-blocking millis() timing so brightness turns the light OFF right away
 *     even in the middle of a 10-second ON window.
 *
 * Wiring:
 *   LDR Sensor Module (4-pin):
 *     VCC -> Arduino 5V
 *     GND -> Arduino GND
 *     AO  -> Arduino A0   (leave DO unused!)
 *
 *   IRFZ44N MOSFET (facing printed "IRFZ44N" label, legs pointing down):
 *     Left   (G - Gate)   -> Arduino D7
 *     Middle (D - Drain)  -> LED / DC Bulb NEGATIVE (-)
 *     Right  (S - Source) -> Common GND (Arduino GND + DC Supply -)
 *
 *   Power & Load:
 *     DC Supply (+) -> LED / DC Bulb (+)
 *     DC Supply (-) -> Common GND
 */

// --- Pin Configuration ---
const int LDR_AO_PIN = A0;          // 4-pin LDR module AO (Analog Output)
const int MOSFET_PIN = 7;           // IRFZ44N Gate (G)
const int STATUS_LED = LED_BUILTIN; // Uno onboard 'L' LED (mirrors output state)

// --- Sensor Direction ---
// Standard 4-pin LM393 LDR modules output:
//   DARK   = HIGHER number (e.g., 650 - 980)
//   BRIGHT = LOWER  number (e.g., 100 - 400)
// If your module reads LOWER in the dark, change this to `false`.
const bool DARK_IS_HIGHER = true;

// --- Hysteresis Thresholds (0 - 1023) ---
const int DARK_THRESHOLD   = 600; // Enters DARK mode when crossing this value
const int BRIGHT_THRESHOLD = 450; // Exits  DARK mode when crossing this value

// --- Blink Cycle Timing (when dark) ---
const unsigned long ON_DURATION_MS  = 10000; // 10 seconds ON
const unsigned long OFF_DURATION_MS = 10000; // 10 seconds OFF
const unsigned long SAMPLE_MS       = 100;   // Sample LDR every 100 ms
const unsigned long HEARTBEAT_MS    = 1000;  // Print status every 1 s

bool isDark          = false;
bool lightIsOn       = false;
unsigned long lastSampleMs    = 0;
unsigned long phaseStartMs    = 0;
unsigned long lastHeartbeatMs = 0;

void setLight(bool turnOn) {
  lightIsOn = turnOn;
  digitalWrite(MOSFET_PIN, turnOn ? HIGH : LOW);
  digitalWrite(STATUS_LED, turnOn ? HIGH : LOW);
}

int readSmoothedAO() {
  long sum = 0;
  for (int i = 0; i < 8; i++) {
    sum += analogRead(LDR_AO_PIN);
    delay(2);
  }
  return (int)(sum / 8);
}

void setup() {
  pinMode(MOSFET_PIN, OUTPUT);
  pinMode(STATUS_LED, OUTPUT);

  setLight(false);

  Serial.begin(9600);
  Serial.println("=== Arduino Uno + LDR (AO -> A0) + IRFZ44N: 10s ON / 10s OFF in Dark ===");
  Serial.print("Thresholds -> Dark ON: ");
  Serial.print(DARK_THRESHOLD);
  Serial.print(" | Bright OFF: ");
  Serial.println(BRIGHT_THRESHOLD);
  Serial.println();
}

void loop() {
  unsigned long now = millis();
  if (now - lastSampleMs < SAMPLE_MS) {
    return;
  }
  lastSampleMs = now;

  int aoValue = readSmoothedAO();

  // 1. Update DARK / BRIGHT state with hysteresis
  bool enteredDark = DARK_IS_HIGHER ? (aoValue >= DARK_THRESHOLD) : (aoValue <= BRIGHT_THRESHOLD);
  bool exitedDark  = DARK_IS_HIGHER ? (aoValue <= BRIGHT_THRESHOLD) : (aoValue >= DARK_THRESHOLD);

  if (!isDark && enteredDark) {
    isDark = true;
    phaseStartMs = now;
    setLight(true); // Start dark cycle with 10s ON
    Serial.print("[DARK] Cycle started -> ON for 10s (AO=");
    Serial.print(aoValue);
    Serial.println(")");
  } else if (isDark && exitedDark) {
    isDark = false;
    setLight(false); // Immediately turn OFF when no longer dark
    Serial.print("[BRIGHT] -> OFF (AO=");
    Serial.print(aoValue);
    Serial.println(")");
  }

  // 2. If DARK, toggle every 10 seconds (10s ON / 10s OFF)
  if (isDark) {
    unsigned long elapsed = now - phaseStartMs;
    if (lightIsOn && elapsed >= ON_DURATION_MS) {
      phaseStartMs = now;
      setLight(false);
      Serial.println("[DARK] 10s ON done -> OFF for 10s");
    } else if (!lightIsOn && elapsed >= OFF_DURATION_MS) {
      phaseStartMs = now;
      setLight(true);
      Serial.println("[DARK] 10s OFF done -> ON for 10s");
    }
  }

  // 3. Status heartbeat every 1 second
  if (now - lastHeartbeatMs >= HEARTBEAT_MS) {
    lastHeartbeatMs = now;
    Serial.print("AO=");
    Serial.print(aoValue);
    Serial.print(" | State=");
    Serial.print(isDark ? "DARK" : "BRIGHT");
    Serial.print(" | D7=");
    Serial.println(lightIsOn ? "ON" : "OFF");
  }
}
