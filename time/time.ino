#include <WiFi.h>
#include <Wire.h>
#include <LiquidCrystal_I2C.h>
#include "time.h"

// --- Configuration ---
const char* ssid     = "Ama";
const char* password = "0621693541xczx";

const char* ntpServer = "pool.ntp.org";
const long  gmtOffset_sec = 25200;      // Timezone offset in seconds (e.g., Thailand GMT+7 = 7 * 3600 = 25200)
const int   daylightOffset_sec = 0;     // Daylight savings offset in seconds (0 if not used)

// --- LCD Settings ---
// Set LCD address to 0x27 or 0x3F for a 16x2 display
LiquidCrystal_I2C lcd(0x27, 16, 2); 

void setup() {
  Serial.begin(115200);

  // Initialize LCD
  lcd.init();
  lcd.backlight();
  lcd.setCursor(0, 0);
  lcd.print("Connecting to:");
  lcd.setCursor(0, 1);
  lcd.print(ssid);

  // Connect to Wi-Fi
  WiFi.begin(ssid, password);
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }
  
  lcd.clear();
  lcd.print("WiFi Connected!");
  delay(1000);

  // Initialize and sync time from NTP
  configTime(gmtOffset_sec, daylightOffset_sec, ntpServer);
}

void loop() {
  struct tm timeinfo;
  if (!getLocalTime(&timeinfo)) {
    lcd.setCursor(0, 0);
    lcd.print("Time Sync Error");
    return;
  }

  // Format Time (HH:MM:SS)
  char timeString[9];
  sprintf(timeString, "%02d:%02d:%02d", timeinfo.tm_hour, timeinfo.tm_min, timeinfo.tm_sec);

  // Format Date (DD/MM/YYYY)
  char dateString[11];
  sprintf(dateString, "%02d/%02d/%04d", timeinfo.tm_mday, timeinfo.tm_mon + 1, timeinfo.tm_year + 1900);

  // Display on LCD
  lcd.setCursor(0, 0);
  lcd.print("Time: ");
  lcd.print(timeString);

  lcd.setCursor(0, 1);
  lcd.print("Date: ");
  lcd.print(dateString);

  delay(1000); // Update every second
}
