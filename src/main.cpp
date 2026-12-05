#include <Arduino.h>
#include <DHT.h>
#include <WiFi.h>
#include <ThingSpeak.h>
#include "secrets.h"
const char* ssid1 = WIFI_SSID1;
const char* password1 = WIFI_PASS1;

const char* ssid2 = WIFI_SSID2;
const char* password2 = WIFI_PASS2;

const char* ssid3 = WIFI_SSID3;
const char* password3 = WIFI_PASS3;

WiFiClient client;

unsigned long channelID = CHANNEL_ID;
const char* writeAPIKey = WRITE_API_KEY;

#define SOIL_PIN 34
#define DHT_PIN 4
#define DHT_TYPE DHT11

DHT dht(DHT_PIN, DHT_TYPE);

void setup() {
    Serial.begin(115200);
    dht.begin();

    Serial.println("Smart Plant Monitoring System Started!");

    WiFi.begin(ssid1, password1);
    Serial.println("Connecting to Hostel WiFi...");

    int attempts = 0;

    while (WiFi.status() != WL_CONNECTED && attempts < 20) {
        delay(500);
        Serial.print(".");
        attempts++;
    }

    if (WiFi.status() != WL_CONNECTED) {
        Serial.println("\nTrying Mobile Hotspot...");

        WiFi.begin(ssid2, password2);
        attempts = 0;

        while (WiFi.status() != WL_CONNECTED && attempts < 20) {
            delay(500);
            Serial.print(".");
            attempts++;
        }
    }

    if (WiFi.status() == WL_CONNECTED) {
        Serial.println("\nWiFi Connected!");
        Serial.println(WiFi.localIP());
        ThingSpeak.begin(client);
    } else {
        Serial.println("\nWiFi Connection Failed!");
    }
}

void loop() {
    int soilValue = analogRead(SOIL_PIN);

    float temperature = dht.readTemperature();
    float humidity = dht.readHumidity();

    Serial.println("-----------------------");
    Serial.print("Soil Moisture Raw Value: ");
    Serial.println(soilValue);

    Serial.print("Temperature: ");
    Serial.print(temperature);
    Serial.println(" °C");

    Serial.print("Humidity: ");
    Serial.print(humidity);
    Serial.println(" %");
    ThingSpeak.setField(1, soilValue);
ThingSpeak.setField(2, temperature);
ThingSpeak.setField(3, humidity);

int response = ThingSpeak.writeFields(channelID, writeAPIKey);

if (response == 200) {
    Serial.println("Data sent to ThingSpeak successfully!");
} else {
    Serial.println("ThingSpeak upload failed. Error: " + String(response));
}
    delay(2000);
}