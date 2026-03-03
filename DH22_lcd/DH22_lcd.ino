#include <Wire.h> 
#include <LiquidCrystal_I2C.h>
#include <DHT.h>

// Configuration
#define DHTPIN 2          // Pin where the DHT22 is connected
#define DHTTYPE DHT22     // Defining the sensor type
DHT dht(DHTPIN, DHTTYPE);

// Set the LCD address to 0x27 for a 16 chars and 2 line display
LiquidCrystal_I2C lcd(0x27, 16, 2);

void setup() {
  dht.begin();
  lcd.init();
  lcd.backlight();
  
  // Opening Screen
  lcd.setCursor(0, 0);
  lcd.print("AeroSense System");
  lcd.setCursor(0, 1);
  lcd.print("Initializing...");
  delay(2000);
  lcd.clear();
}

void loop() {
  // Reading temperature or humidity takes about 250 milliseconds!
  float h = dht.readHumidity();
  float t = dht.readTemperature(); // Celsius

  // Check if any reads failed and exit early (to try again).
  if (isnan(h) || isnan(t)) {
    lcd.setCursor(0, 0);
    lcd.print("Sensor Error!   ");
    return;
  }

  // Display Temperature
  lcd.setCursor(0, 0);
  lcd.print("Temp: ");
  lcd.print(t, 1); // 1 decimal place
  lcd.print((char)223); // Degree symbol
  lcd.print("C");

  // Display Humidity
  lcd.setCursor(0, 1);
  lcd.print("Humid: ");
  lcd.print(h, 1);
  lcd.print("%");

  delay(2000); // Wait 2 seconds between measurements
}