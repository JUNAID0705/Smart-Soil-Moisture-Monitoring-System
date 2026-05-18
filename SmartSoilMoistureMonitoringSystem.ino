#include <Wire.h>
#include <LiquidCrystal_I2C.h>
#include <Adafruit_Sensor.h>
#include <Adafruit_BME680.h>
#include <RTClib.h>

// Initialize I2C Devices
LiquidCrystal_I2C lcd(0x27, 16, 2); // 0x27 is the standard I2C address for most LCDs
Adafruit_BME680 bme;                // BME680 sensor
RTC_DS3231 rtc;                     // DS3231 Real Time Clock

// Define Soil Sensor Pin
#define SOIL_PIN A0

// Calibration Values (You will likely need to adjust these!)
// Capacitive sensors output higher values when DRY and lower values when WET.
const int dryValue = 600;  // Analog reading in completely dry air
const int wetValue = 250;  // Analog reading when submerged in a glass of water

void setup() {
  Serial.begin(9600);
  
  // 1. Initialize LCD
  lcd.init();
  lcd.backlight();
  lcd.setCursor(0,0);
  lcd.print("System Starting");

  // 2. Initialize RTC
  if (!rtc.begin()) {
    lcd.clear();
    lcd.print("RTC Error");
    while (1); // Halt execution if RTC is missing
  }
  
  // If the RTC lost power (e.g., dead battery), set it to the time the code was compiled
  if (rtc.lostPower()) {
    rtc.adjust(DateTime(F(__DATE__), F(__TIME__))); 
  }

  // 3. Initialize BME680
  // Note: Try bme.begin(0x76) if the standard 0x77 fails
  if (!bme.begin()) {
    lcd.clear();
    lcd.print("BME680 Error");
    while (1); // Halt execution if BME680 is missing
  }
  
  // Set up BME680 oversampling for basic temp/humidity
  bme.setTemperatureOversampling(BME680_OS_8X);
  bme.setHumidityOversampling(BME680_OS_2X);
  
  delay(2000); // Give the user time to read the startup screen
}

void loop() {
  // --- READ SENSORS ---
  
  // 1. Read RTC Time
  DateTime now = rtc.now();

  // 2. Read BME680 (Temp & Hum)
  bme.performReading(); // Instructs the BME to take a measurement

  // 3. Read Soil Moisture & Convert to Percentage
  int soilRaw = analogRead(SOIL_PIN);
  
  // Map the raw analog value to a 0-100% scale
  int soilPercent = map(soilRaw, dryValue, wetValue, 0, 100);
  
  // Constrain ensures the value doesn't go below 0% or above 100% if raw values drift
  soilPercent = constrain(soilPercent, 0, 100); 

  // --- DISPLAY ON LCD ---
  
  lcd.clear();
  
  // ROW 1: Display Time and Soil Moisture (e.g., "14:30 Soil:45%")
  lcd.setCursor(0, 0);
  if (now.hour() < 10) lcd.print('0'); // Add leading zero
  lcd.print(now.hour(), DEC);
  lcd.print(':');
  if (now.minute() < 10) lcd.print('0'); // Add leading zero
  lcd.print(now.minute(), DEC);
  
  lcd.print(" Sl:");
  lcd.print(soilPercent);
  lcd.print("%");

  // ROW 2: Display Temp and Humidity (e.g., "24.5C  60.2%")
  lcd.setCursor(0, 1);
  lcd.print(bme.temperature, 1); // Print with 1 decimal point
  lcd.print("C  ");
  lcd.print(bme.humidity, 1);    // Print with 1 decimal point
  lcd.print("%");

  // Wait 2 seconds before the next update
  delay(2000);
}