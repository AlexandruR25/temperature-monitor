/* --------------------------------------------------------------------------
 * Proiect: ESP32 + DHT11 -> HTTP POST JSON
 * Fisier : main.cpp
 * 
 * ✅ NOTĂ: Logica originală a fost păstrată 100%. Am adăugat DOAR comentarii și
 *          documentație (README) pentru publicare pe GitHub / evaluare.
 * 
 * Descriere:
 *  - Se conectează la Wi‑Fi (SSID/PASS definite ca macro-uri).
 *  - Citește temperatura și umiditatea de la senzorul DHT11 pe GPIO 4.
 *  - Trimite un JSON prin HTTP POST la un endpoint (ex: Flask) la un interval fix.
 * 
 * JSON trimis:
 *  {"temperature": <float>, "humidity": <float>}
 * 
 * Sugestii bune practici:
 *  - NU păstrați parole reale în cod (folosiți secrets.h sau variabile de mediu).
 *  - Folosiți HTTPS în producție și validați certificatele.
 * 
 * Revizie comentarii: 2025-10-16
 * -------------------------------------------------------------------------- */

#include <WiFi.h>
#include <HTTPClient.h>
#include "DHT.h"

#define WIFI_SSID "Alex"
#define WIFI_PASS "nudauparola"
#define DHT_PIN GPIO_NUM_4
#define HTTP_URL "http://172.20.10.4:5000/add"

#define DHT_TYPE DHT11
DHT dht(DHT_PIN, DHT_TYPE);

void setup() {
  // Inițializează consola serială pentru debugging
Serial.begin(115200);

  // Initialize DHT sensor
  // Pornește senzorul DHT
dht.begin();

  // Connect to WiFi
  // Conectare la rețeaua Wi‑Fi (SSID/PASS definite mai sus)
WiFi.begin(WIFI_SSID, WIFI_PASS);
  Serial.print("Connecting to WiFi");
  // Așteaptă până când conexiunea Wi‑Fi este stabilită
while (WiFi.status() != WL_CONNECTED) {
    delay(1000);
    Serial.print(".");
  }
  Serial.println("\nWiFi connected");
  Serial.println("IP address: " + WiFi.localIP().toString());
}

void loop() {
  
  if (WiFi.status() == WL_CONNECTED) {
    // Creează un client HTTP pentru trimiterea cererii POST
HTTPClient http;
    http.begin(HTTP_URL);
    http.addHeader("Content-Type", "application/json");

    // Read temperature and humidity
    // Citește temperatura (°C) și umiditatea (%)
float temperature = dht.readTemperature();
    float humidity = dht.readHumidity();

    // Verifică dacă citirea de la DHT a eșuat
if (isnan(temperature) || isnan(humidity)) {
      Serial.println("Failed to read from DHT sensor!");
    } else {
      // Create JSON payload
      // Construieste payload-ul JSON manual (alternativ: ArduinoJson)
String jsonPayload = "{";
      jsonPayload += "\"temperature\": " + String(temperature, 1) + ", ";
      jsonPayload += "\"humidity\": " + String(humidity, 1);
      jsonPayload += "}";

      // Send HTTP POST request
      // Trimite cererea POST cu payload-ul JSON
int httpResponseCode = http.POST(jsonPayload);
      if (httpResponseCode > 0) {
        String response = http.getString();
        Serial.println("Server response: " + response);
      } else {
        Serial.println("Error sending POST: " + String(httpResponseCode));
      }

      http.end();
    }
  } else {
    Serial.println("WiFi not connected");
  }

  // Interval de eșantionare: 10s (ajustează după nevoie)
delay(10000); // Send data every 10 seconds
}
