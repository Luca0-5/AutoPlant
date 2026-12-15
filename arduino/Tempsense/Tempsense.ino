#include <Wire.h>
#include <Adafruit_Sensor.h>
#include <Adafruit_BME280.h>

Adafruit_BME280 bme;  // Create BME280 sensor object
bool bme280_initialized = false;

void setup() {
    Serial.begin(115200);
    Wire.begin();  // Initialize I2C (SDA=21, SCL=22)

    // Try 0x76 first, then 0x77 (SparkFun boards default to 0x77)
    bme280_initialized = bme.begin(0x76) || bme.begin(0x77);
    if (!bme280_initialized) {
        Serial.println("Warning: BME280 not found! Check wiring.");
    }
}

void loop() {
    if (bme280_initialized) {
        float temperatureC = bme.readTemperature();
        float temperatureF = (temperatureC * 9.0 / 5.0) + 32.0;  // Convert to Fahrenheit

        Serial.print("Temperature: ");
        Serial.print(temperatureC);
        Serial.print("°C / ");
        Serial.print(temperatureF);
        Serial.println("°F");
    } else {
        Serial.println("BME280 data unavailable.");
    }

    delay(1000);  // Delay 1 second
}