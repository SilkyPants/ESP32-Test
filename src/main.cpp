#include <Arduino.h>
#include "WiFi.h"

void setup() {
    Serial.begin(115200);
    pinMode(LED_PIN, OUTPUT);
    
    WiFi.mode(WIFI_STA);
    WiFi.disconnect();
    
    Serial.println("ESP32-C3 SuperMini Initialized");
}

void loop() {
    // Blink Logic (Active Low: LOW = ON, HIGH = OFF)
    // The SuperMini has its onboard LED on GPIO 8. Note that on many SuperMini boards, the LED is active-low (it turns ON when the pin is LOW).
    digitalWrite(LED_PIN, LOW); 
    Serial.println("Scanning WiFi...");

    int n = WiFi.scanNetworks();
    
    digitalWrite(LED_PIN, HIGH); // LED OFF
    
    if (n == 0) {
        Serial.println("No networks found.");
    } else {
        Serial.printf("Found %d networks:\n", n);
        for (int i = 0; i < n; ++i) {
            Serial.printf("%d: %s (%d dBm)\n", i + 1, WiFi.SSID(i).c_str(), WiFi.RSSI(i));
        }
    }
    
    delay(5000);
}