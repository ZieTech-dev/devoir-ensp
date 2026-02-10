/*
 * ESP32 - DHT11 Sensor Monitoring (PlatformIO)
 *
 * Reads DHT11 data and sends it to a Django server via HTTP POST.
 *
 * Hardware:
 * - ESP32
 * - DHT11 on GPIO 4
 * - WiFi
 *
 * Libraries (PlatformIO lib_deps):
 * - adafruit/DHT sensor library
 * - adafruit/Adafruit Unified Sensor
 */

#include <WiFi.h>
#include <HTTPClient.h>
#include <DHT.h>

// WiFi configuration - replace with your credentials
const char* ssid = "𝙋𝘼𝙐𝙇 𝙀𝙈𝙈";
const char* password = "Emaurice.147#";

// Django server URL - replace with your server IP/hostname
// Note: 127.0.0.1 refers to the ESP32 itself, not your PC.
const char* serverUrl = "http://172.20.10.7:8000/api/receive/";

// DHT11 configuration
#define DHTPIN 4
#define DHTTYPE DHT11

DHT dht(DHTPIN, DHTTYPE);

// Send interval (ms)
const unsigned long sendInterval = 10000;
unsigned long lastSendTime = 0;

void connectToWiFi();
void readAndSendData();

void setup() {
  Serial.begin(115200);
  delay(1000);

  Serial.println("\n=================================");
  Serial.println("ESP32 - DHT11 Sensor Monitoring");
  Serial.println("=================================\n");

  dht.begin();
  Serial.println("DHT11 initialized");

  connectToWiFi();
}

void loop() {
  if (WiFi.status() != WL_CONNECTED) {
    Serial.println("WiFi disconnected, reconnecting...");
    connectToWiFi();
  }

  if (millis() - lastSendTime >= sendInterval) {
    readAndSendData();
    lastSendTime = millis();
  }

  delay(100);
}

void connectToWiFi() {
  Serial.print("Connecting to WiFi");
  WiFi.begin(ssid, password);

  int attempts = 0;
  while (WiFi.status() != WL_CONNECTED && attempts < 20) {
    delay(500);
    Serial.print(".");
    attempts++;
  }

  if (WiFi.status() == WL_CONNECTED) {
    Serial.println("\nWiFi connected");
    Serial.print("IP address: ");
    Serial.println(WiFi.localIP());
    Serial.print("Signal strength: ");
    Serial.print(WiFi.RSSI());
    Serial.println(" dBm\n");
  } else {
    Serial.println("\nWiFi connection failed");
    Serial.println("Check your WiFi credentials\n");
  }
}

void readAndSendData() {
  Serial.println("---------------------------------");

  float humidity = dht.readHumidity();
  float temperature = dht.readTemperature();

  if (isnan(humidity) || isnan(temperature)) {
    Serial.println("DHT11 read error");
    Serial.println("Check wiring:");
    Serial.println("- VCC -> 3.3V");
    Serial.println("- GND -> GND");
    Serial.println("- DATA -> GPIO4");
    return;
  }

  Serial.println("Sensor data:");
  Serial.print("  Temperature: ");
  Serial.print(temperature);
  Serial.println(" C");
  Serial.print("  Humidity: ");
  Serial.print(humidity);
  Serial.println(" %");

  if (WiFi.status() == WL_CONNECTED) {
    HTTPClient http;
    http.begin(serverUrl);
    http.addHeader("Content-Type", "application/json");

    String jsonData = "{\"temperature\":" + String(temperature, 2) +
                      ",\"humidity\":" + String(humidity, 2) + "}";

    Serial.println("\nSending data to server...");
    Serial.print("  URL: ");
    Serial.println(serverUrl);
    Serial.print("  JSON: ");
    Serial.println(jsonData);

    int httpResponseCode = http.POST(jsonData);

    if (httpResponseCode > 0) {
      Serial.print("Server response: HTTP ");
      Serial.println(httpResponseCode);

      if (httpResponseCode == 201) {
        Serial.println("Data stored successfully");
      }

      String response = http.getString();
      Serial.print("  Response: ");
      Serial.println(response);
    } else {
      Serial.print("HTTP error: ");
      Serial.println(httpResponseCode);
      Serial.println("Check:");
      Serial.println("- Server IP/URL");
      Serial.println("- Django server is running");
      Serial.println("- Firewall allows the connection");
    }

    http.end();
  } else {
    Serial.println("WiFi not connected");
  }

  Serial.println("---------------------------------\n");
}
