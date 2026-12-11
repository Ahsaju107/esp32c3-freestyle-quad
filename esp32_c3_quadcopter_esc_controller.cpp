/**
 * @file esp32c3_quad_esc_controller.ino
 * @brief Penggerak 4 Motor ESC Drone via ESP32-C3 SuperMini (PWM 50Hz)
 * @details Menghasilkan sinyal PWM standar ESC (1000–2000 us) pada pin IO1–IO4
 *          dengan urutan arming otomatis sebelum menaikkan throttle.
 */

#include <Arduino.h>

// Definisi pin sinyal ESC (ESP32-C3 SuperMini)
constexpr int PIN_M1 = 1; // IO1 -> ESC 1 Signal 1
constexpr int PIN_M2 = 2; // IO2 -> ESC 1 Signal 2
constexpr int PIN_M3 = 3; // IO3 -> ESC 1 Signal 3
constexpr int PIN_M4 = 4; // IO4 -> ESC 1 Signal 4

constexpr int MOTORS[4] = {PIN_M1, PIN_M2, PIN_M3, PIN_M4};

// Parameter PWM standar ESC (50 Hz = periode 20.000 mikrodetik)
constexpr int PWM_PERIOD_US      = 20000;
constexpr int THROTTLE_MIN_US    = 1000;
constexpr int THROTTLE_MAX_US    = 2000;
constexpr int THROTTLE_TAKEOFF_US = 1650; // ~65% throttle
constexpr int ARMING_CYCLES      = 100;   // 100 x 20ms = 2 detik

/**
 * @brief Mengirimkan satu siklus pulsa PWM 50Hz ke keempat kanal ESC secara serentak.
 * @param pulseUs Lebar pulsa dalam mikrodetik (1000 - 2000 us).
 */
void setThrottle(int pulseUs) {
  pulseUs = constrain(pulseUs, THROTTLE_MIN_US, THROTTLE_MAX_US);

  for (int i = 0; i < 4; i++) {
    digitalWrite(MOTORS[i], HIGH);
  }
  delayMicroseconds(pulseUs);

  for (int i = 0; i < 4; i++) {
    digitalWrite(MOTORS[i], LOW);
  }

  // Jeda sisa periode 50Hz (20.000 mikrodetik)
  delayMicroseconds(PWM_PERIOD_US - pulseUs);
}

void setup() {
  Serial.begin(115200);

  for (int i = 0; i < 4; i++) {
    pinMode(MOTORS[i], OUTPUT);
    digitalWrite(MOTORS[i], LOW);
  }

  // Arming ESC: kirim sinyal minimum (1000 us) selama 2 detik
  Serial.println("Arming ESC...");
  for (int i = 0; i < ARMING_CYCLES; i++) {
    setThrottle(THROTTLE_MIN_US);
  }
  Serial.println("ESC Ready - Lepas landas!");
}

void loop() {
  // Naikkan gas ke 1650 us (sekitar 65% throttle) supaya drone terangkat
  setThrottle(THROTTLE_TAKEOFF_US);
}