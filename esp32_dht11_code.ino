/*
 * Code ESP32 - DHT11 Sensor Monitoring
 * 
 * Ce code lit les données du capteur DHT11 et les envoie
 * au serveur Django via HTTP POST
 * 
 * Matériel requis:
 * - ESP32
 * - DHT11 connecté à la broche D4 (GPIO 4)
 * - Connexion WiFi
 * 
 * Bibliothèques nécessaires (à installer via le gestionnaire de bibliothèques Arduino):
 * - DHT sensor library by Adafruit
 * - Adafruit Unified Sensor
 */

#include <WiFi.h>
#include <HTTPClient.h>
#include <DHT.h>

// Configuration WiFi - REMPLACEZ PAR VOS IDENTIFIANTS
const char* ssid = "𝙋𝘼𝙐𝙇 𝙀𝙈𝙈";
const char* password = "Emaurice.147#";

// Configuration du serveur Django - REMPLACEZ PAR L'IP DE VOTRE SERVEUR
const char* serverUrl = "http://127.0.0.1:8000/api/receive/";

// Configuration DHT11
#define DHTPIN 4          // Broche D4 (GPIO4) de l'ESP32
#define DHTTYPE DHT11     // Type de capteur DHT11

DHT dht(DHTPIN, DHTTYPE);

// Intervalle d'envoi des données (en millisecondes)
const unsigned long sendInterval = 10000; // 10 secondes
unsigned long lastSendTime = 0;

void setup() {
  // Initialisation de la communication série
  Serial.begin(115200);
  delay(1000);
  
  Serial.println("\n=================================");
  Serial.println("ESP32 - DHT11 Sensor Monitoring");
  Serial.println("=================================\n");
  
  // Initialisation du capteur DHT11
  dht.begin();
  Serial.println("✓ Capteur DHT11 initialisé");
  
  // Connexion au WiFi
  connectToWiFi();
}

void loop() {
  // Vérifier si le WiFi est connecté
  if (WiFi.status() != WL_CONNECTED) {
    Serial.println("⚠ WiFi déconnecté, reconnexion...");
    connectToWiFi();
  }
  
  // Envoyer les données toutes les X secondes
  if (millis() - lastSendTime >= sendInterval) {
    readAndSendData();
    lastSendTime = millis();
  }
  
  delay(100);
}

void connectToWiFi() {
  Serial.print("Connexion au WiFi");
  WiFi.begin(ssid, password);
  
  int attempts = 0;
  while (WiFi.status() != WL_CONNECTED && attempts < 20) {
    delay(500);
    Serial.print(".");
    attempts++;
  }
  
  if (WiFi.status() == WL_CONNECTED) {
    Serial.println("\n✓ WiFi connecté!");
    Serial.print("Adresse IP: ");
    Serial.println(WiFi.localIP());
    Serial.print("Puissance du signal: ");
    Serial.print(WiFi.RSSI());
    Serial.println(" dBm\n");
  } else {
    Serial.println("\n✗ Échec de connexion WiFi");
    Serial.println("Vérifiez vos identifiants WiFi\n");
  }
}

void readAndSendData() {
  Serial.println("─────────────────────────────────");
  
  // Lecture de la température et de l'humidité
  float humidity = dht.readHumidity();
  float temperature = dht.readTemperature();
  
  // Vérifier si la lecture a échoué
  if (isnan(humidity) || isnan(temperature)) {
    Serial.println("✗ Erreur de lecture du capteur DHT11!");
    Serial.println("  Vérifiez les connexions:");
    Serial.println("  - VCC → 3.3V");
    Serial.println("  - GND → GND");
    Serial.println("  - DATA → GPIO4 (D4)");
    return;
  }
  
  // Afficher les données localement
  Serial.println("📊 Données du capteur:");
  Serial.print("  Température: ");
  Serial.print(temperature);
  Serial.println(" °C");
  Serial.print("  Humidité: ");
  Serial.print(humidity);
  Serial.println(" %");
  
  // Envoyer les données au serveur Django
  if (WiFi.status() == WL_CONNECTED) {
    HTTPClient http;
    
    http.begin(serverUrl);
    http.addHeader("Content-Type", "application/json");
    
    // Créer le JSON à envoyer
    String jsonData = "{\"temperature\":" + String(temperature, 2) + 
                      ",\"humidity\":" + String(humidity, 2) + "}";
    
    Serial.println("\n📤 Envoi des données au serveur...");
    Serial.print("  URL: ");
    Serial.println(serverUrl);
    Serial.print("  JSON: ");
    Serial.println(jsonData);
    
    // Envoyer la requête POST
    int httpResponseCode = http.POST(jsonData);
    
    // Afficher le résultat
    if (httpResponseCode > 0) {
      Serial.print("✓ Réponse du serveur: HTTP ");
      Serial.println(httpResponseCode);
      
      if (httpResponseCode == 201) {
        Serial.println("  ✓ Données enregistrées avec succès!");
      }
      
      String response = http.getString();
      Serial.print("  Réponse: ");
      Serial.println(response);
    } else {
      Serial.print("✗ Erreur HTTP: ");
      Serial.println(httpResponseCode);
      Serial.println("  Vérifiez:");
      Serial.println("  - L'adresse IP du serveur");
      Serial.println("  - Le serveur Django est démarré");
      Serial.println("  - Le pare-feu autorise la connexion");
    }
    
    http.end();
  } else {
    Serial.println("✗ WiFi non connecté");
  }
  
  Serial.println("─────────────────────────────────\n");
}
