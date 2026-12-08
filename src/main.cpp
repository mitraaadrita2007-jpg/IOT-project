#include <Arduino.h>
#include <DHT.h>
#include <WiFi.h>
#include <ThingSpeak.h>
#include "secrets.h"

// WiFi Credentials
const char* ssid1 = WIFI_SSID1;
const char* password1 = WIFI_PASS1;

const char* ssid2 = WIFI_SSID2;
const char* password2 = WIFI_PASS2;

const char* ssid3 = WIFI_SSID3;
const char* password3 = WIFI_PASS3;

// ThingSpeak Setup
WiFiClient client;

unsigned long channelID = CHANNEL_ID;
const char* writeAPIKey = WRITE_API_KEY;

// Sensor Pins
#define SOIL_PIN 34
#define DHT_PIN 4
#define DHT_TYPE DHT11

DHT dht(DHT_PIN, DHT_TYPE);


// Calculate Soil Moisture
int calculateSoilMoisture(int soilValue) {

    const int DRY_VALUE = 4095;
    const int WET_VALUE = 0;

    int soilMoisture = map(soilValue, DRY_VALUE, WET_VALUE, 0, 100);

    soilMoisture = constrain(soilMoisture, 0, 100);

    return soilMoisture;
}


// Connect to WiFi
bool connectToWiFi() {

    const char* networks[] = {ssid1, ssid2, ssid3};
    const char* passwords[] = {password1, password2, password3};

    WiFi.mode(WIFI_STA);

    for (int i = 0; i < 3; i++) {

        Serial.print("Connecting to WiFi network ");
        Serial.println(i + 1);

        WiFi.disconnect();
        delay(500);

        WiFi.begin(networks[i], passwords[i]);

        int attempts = 0;

        while (WiFi.status() != WL_CONNECTED && attempts < 20) {
            delay(500);
            Serial.print(".");
            attempts++;
        }

        if (WiFi.status() == WL_CONNECTED) {

            Serial.println("\nWiFi Connected!");

            Serial.print("IP Address: ");
            Serial.println(WiFi.localIP());

            ThingSpeak.begin(client);

            return true;
        }
    }

    Serial.println("\nAll WiFi connections failed!");

    return false;
}


// Print Sensor Data
void printSensorData(int soilValue, int soilMoisture,
                     float temperature, float humidity) {

    Serial.println("-----------------------");

    Serial.print("Soil Moisture Raw Value: ");
    Serial.println(soilValue);

    Serial.print("Soil Moisture: ");
    Serial.print(soilMoisture);
    Serial.println(" %");

    if (soilMoisture < 30) {
        Serial.println("Soil Status: DRY");
        Serial.println("Recommendation: Plant needs watering!");
    }
    else if (soilMoisture < 70) {
        Serial.println("Soil Status: MODERATE");
        Serial.println("Recommendation: Soil moisture is sufficient.");
    }
    else {
        Serial.println("Soil Status: WET");
        Serial.println("Recommendation: Soil is sufficiently wet. Avoid watering.");
    }

    Serial.print("Temperature: ");
    Serial.print(temperature);
    Serial.println(" °C");

    Serial.print("Humidity: ");
    Serial.print(humidity);
    Serial.println(" %");

    Serial.println("-----------------------");
}


// Setup
void setup() {

    Serial.begin(115200);

    analogReadResolution(12);

    dht.begin();

    Serial.println("Smart Plant Monitoring System Started!");

    connectToWiFi();
}


// Main Loop
void loop() {

    // Check WiFi Connection
    if (WiFi.status() != WL_CONNECTED) {

        Serial.println("WiFi disconnected! Trying to reconnect...");

        if (!connectToWiFi()) {

            Serial.println("Reconnection failed. Retrying later...");

            delay(5000);

            return;
        }
    }

    // Read Soil Moisture
    int soilValue = analogRead(SOIL_PIN);

    int soilMoisture = calculateSoilMoisture(soilValue);

    // Read DHT11 Sensor
    float temperature = dht.readTemperature();

    float humidity = dht.readHumidity();

    // Check Sensor Readings
    if (isnan(temperature) || isnan(humidity)) {

        Serial.println("ERROR: DHT11 sensor reading failed!");

        if (isnan(temperature)) {
            Serial.println("Temperature reading is invalid.");
        }

        if (isnan(humidity)) {
            Serial.println("Humidity reading is invalid.");
        }

        delay(2000);

        return;
    }

    // Print Sensor Data
    printSensorData(soilValue, soilMoisture, temperature, humidity);

    // Upload Data to ThingSpeak
    ThingSpeak.setField(1, soilMoisture);
    ThingSpeak.setField(2, temperature);
    ThingSpeak.setField(3, humidity);

int response = ThingSpeak.writeFields(channelID, writeAPIKey);

if (response == 200) {

    Serial.println("Data sent to ThingSpeak successfully!");

}
else {

    Serial.println("First upload failed. Retrying...");

    delay(2000);

    response = ThingSpeak.writeFields(channelID, writeAPIKey);

    if (response == 200) {

        Serial.println("Data uploaded successfully on retry!");

    }
    else {

        Serial.print("Upload failed. Error code: ");
        Serial.println(response);

    }
}

    if (response == 200) {
        Serial.println("Data sent to ThingSpeak successfully!");
    }
    else if (response == -301) {
        Serial.println("Connection to ThingSpeak failed!");
    }
    else if (response == 0) {
        Serial.println("No response from ThingSpeak!");
    }
    else {
        Serial.print("ThingSpeak upload failed. HTTP Error: ");
        Serial.println(response);
    }

    // Wait 20 Seconds
    Serial.println("Waiting 20 seconds for next update...");

    delay(20000);
}
