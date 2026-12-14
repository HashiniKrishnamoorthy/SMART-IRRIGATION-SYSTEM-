/*
 * Smart Irrigation System
 * Automating the irrigation process by analysing soil (and optionally weather) conditions
 *
 * B.Tech ECE Social Relevant Project, Sree Vidyanikethan Engineering College (2019-2023)
 * Team project, 5 members. Cleaned-up base code by Hashini Krishnamoorthy.
 *
 * What it does:
 *   1. Reads the soil moisture sensor on A0.
 *   2. Turns the water pump ON (through a relay) when the soil is dry,
 *      and OFF when it is wet enough.
 *   3. Shows pump status and moisture level on a 16x2 I2C LCD.
 *   4. (Optional) Reads a DHT11 temperature/humidity sensor and skips
 *      watering when humidity is very high (rain is likely).
 *
 * Hardware: Arduino Uno, capacitive or resistive soil moisture sensor,
 *           1-channel 5V relay module, 16x2 LCD with I2C backpack,
 *           small DC submersible pump + its own power supply,
 *           optional DHT11. See CIRCUIT.md for wiring.
 *
 * Libraries (install from Arduino IDE > Library Manager):
 *   - LiquidCrystal I2C (Frank de Brabander)
 *   - DHT sensor library (Adafruit), only if ENABLE_WEATHER is 1
 */

#include <Wire.h>
#include <LiquidCrystal_I2C.h>

// ---------------- Configuration ----------------

#define ENABLE_WEATHER 0          // 1 = use DHT11 weather check, 0 = soil only (original project)

const uint8_t SOIL_PIN   = A0;    // soil moisture sensor analog output
const uint8_t RELAY_PIN  = 2;     // relay module IN pin
const uint8_t LCD_ADDR   = 0x27;  // try 0x3F if the LCD stays blank

// Most relay modules are "active LOW": writing LOW switches the relay ON.
const uint8_t RELAY_ON   = LOW;
const uint8_t RELAY_OFF  = HIGH;

// Sensor readings: HIGH number = DRY soil, LOW number = WET soil.
// Calibrate these for your own sensor and soil (see README).
const int DRY_THRESHOLD  = 950;   // above this: soil is dry, start pump
const int WET_THRESHOLD  = 300;   // below this: soil is wet
const int STOP_THRESHOLD = 900;   // pump keeps running until reading drops below this
                                  // (the gap from 950 to 900 stops the pump flickering on/off)

const unsigned long READ_INTERVAL_MS = 1000;

#if ENABLE_WEATHER
  #include <DHT.h>
  const uint8_t DHT_PIN = 4;
  const float RAIN_LIKELY_HUMIDITY = 85.0;  // % relative humidity
  DHT dht(DHT_PIN, DHT11);
#endif

// ---------------- Globals ----------------

LiquidCrystal_I2C lcd(LCD_ADDR, 16, 2);
bool pumpOn = false;
unsigned long lastRead = 0;

// ---------------- Helpers ----------------

void setPump(bool on) {
  pumpOn = on;
  digitalWrite(RELAY_PIN, on ? RELAY_ON : RELAY_OFF);
}

const char* moistureLabel(int value) {
  if (value < WET_THRESHOLD)  return "HIGH";
  if (value > DRY_THRESHOLD)  return "LOW ";
  return "MID ";
}

bool rainLikely() {
#if ENABLE_WEATHER
  float humidity = dht.readHumidity();
  if (isnan(humidity)) return false;      // sensor error: do not block watering
  return humidity >= RAIN_LIKELY_HUMIDITY;
#else
  return false;
#endif
}

// ---------------- Setup ----------------

void setup() {
  Serial.begin(9600);

  pinMode(RELAY_PIN, OUTPUT);
  setPump(false);                          // pump OFF at start-up

#if ENABLE_WEATHER
  dht.begin();
#endif

  lcd.init();
  lcd.backlight();
  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print("IRRIGATION");
  lcd.setCursor(0, 1);
  lcd.print("SYSTEM IS ON");
  for (int col = 12; col <= 15; col++) {   // small loading animation
    lcd.setCursor(col, 1);
    lcd.print(".");
    delay(500);
  }
  lcd.clear();
}

// ---------------- Main loop ----------------

void loop() {
  if (millis() - lastRead < READ_INTERVAL_MS) return;
  lastRead = millis();

  int value = analogRead(SOIL_PIN);
  bool rain = rainLikely();

  // Decide pump state (with hysteresis)
  if (!pumpOn && value > DRY_THRESHOLD && !rain) {
    setPump(true);
  } else if (pumpOn && (value < STOP_THRESHOLD || rain)) {
    setPump(false);
  }

  // Serial log, open Tools > Serial Monitor at 9600 baud
  Serial.print("moisture=");
  Serial.print(value);
  Serial.print(" pump=");
  Serial.print(pumpOn ? "ON" : "OFF");
  Serial.print(" rainLikely=");
  Serial.println(rain ? "yes" : "no");

  // LCD
  lcd.setCursor(0, 0);
  lcd.print(pumpOn ? "MOTOR IS ON     " : (rain ? "RAIN LIKELY:SKIP" :"MOTOR IS OFF    "));
  lcd.setCursor(0, 1);
  lcd.print("MOISTURE : ");
  lcd.print(moistureLabel(value));
}
