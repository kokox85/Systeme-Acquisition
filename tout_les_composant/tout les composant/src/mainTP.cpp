// /*
//  * ===============================================
//  * Station Météo ESP32-S2 avec WiFi
//  * ===============================================
//  * 
//  * Capteurs:
//  * - DHT22 (température et humidité)
//  * - SGP30 (CO2)
//  * - Écran OLED SSD1306
//  * - WiFi eduroam
//  */

// #include <Arduino.h>
// #include <DHT.h>
// #include <Wire.h>
// #include "sgp30.h"
// #include <SSD1306Wire.h>
// #include <WiFi.h>
// #include "esp_wpa2.h"
// #include <time.h>

// // ===============================================
// // CONFIGURATION
// // ===============================================

// // DHT22
// #define DHTPIN 4
// #define DHTTYPE DHT22

// // I2C (SGP30 + OLED sur le même bus)
// #define SDA_PIN 8
// #define SCL_PIN 9

// // WiFi eduroam
// const char* ssid = "eduroam";
// const char* username = "splault";
// const char* password = "Ficelle.#36180.#";

// // Configuration NTP
// const char* ntpServer = "pool.ntp.org";
// const long gmtOffset_sec = 3600;       // GMT+1 (France)
// const int daylightOffset_sec = 0;      // Pas d'heure d'été

// // ===============================================
// // OBJETS
// // ===============================================
// DHT dht(DHTPIN, DHTTYPE);
// SSD1306Wire display(0x3C, SDA_PIN, SCL_PIN);

// // ===============================================
// // FONCTION: Connexion WiFi eduroam
// // ===============================================
// void connectWiFi() {
//   Serial.println("\n--- Connexion WiFi eduroam ---");
  
//   // Réinitialiser WiFi complètement
//   WiFi.disconnect(true);
//   delay(100);
//   WiFi.mode(WIFI_STA);
//   delay(500);
  
//   // Configuration WPA2 Enterprise
//   esp_wifi_sta_wpa2_ent_set_identity((uint8_t *)username, strlen(username));
//   esp_wifi_sta_wpa2_ent_set_username((uint8_t *)username, strlen(username));
//   esp_wifi_sta_wpa2_ent_set_password((uint8_t *)password, strlen(password));
//   esp_wifi_sta_wpa2_ent_enable();
  
//   WiFi.begin(ssid);
//   Serial.print("SSID: ");
//   Serial.println(ssid);
//   Serial.print("Username: ");
//   Serial.println(username);
  
//   Serial.print("Connexion en cours");
//   int attempts = 0;
//   while (WiFi.status() != WL_CONNECTED && attempts < 40) {
//     delay(500);
//     Serial.print(".");
//     attempts++;
//   }
//   Serial.println();
  
//   if (WiFi.status() == WL_CONNECTED) {
//     Serial.println("WiFi connecte!");
//     Serial.print("IP: ");
//     Serial.println(WiFi.localIP());
    
//     // Synchroniser l'heure via NTP
//     Serial.println("\n--- Synchronisation NTP ---");
//     configTime(gmtOffset_sec, daylightOffset_sec, ntpServer);
//     Serial.println("Recuperation de l'heure...");
//     delay(2000);
    
//     struct tm timeinfo;
//     if (getLocalTime(&timeinfo)) {
//       char buffer[64];
//       strftime(buffer, sizeof(buffer), "%d/%m/%Y %H:%M:%S", &timeinfo);
//       Serial.print("Heure NTP: ");
//       Serial.println(buffer);
//     } else {
//       Serial.println("Erreur recuperation heure NTP");
//     }
//   } else {
//     Serial.print("Erreur connexion WiFi (Code: ");
//     Serial.print(WiFi.status());
//     Serial.println(")");
//     Serial.println("WL_IDLE_STATUS=0, WL_NO_SSID_AVAIL=1, WL_SCAN_COMPLETED=2");
//     Serial.println("WL_CONNECTED=3, WL_CONNECT_FAILED=4, WL_CONNECTION_LOST=5");
//     Serial.println("WL_DISCONNECTED=6");
//   }
// }

// // ===============================================
// // SETUP
// // ===============================================
// void setup() {
//   Serial.begin(115200);
//   delay(1000);
  
//   Serial.println("\n========================================");
//   Serial.println("   STATION METEO ESP32-S2");
//   Serial.println("========================================");
  
//   // Initialiser I2C
//   Serial.println("\n--- Initialisation I2C ---");
//   Wire.begin(SDA_PIN, SCL_PIN);
//   delay(100);
  
//   // Scanner I2C
//   Serial.println("Scan bus I2C...");
//   for (byte i = 1; i < 127; i++) {
//     Wire.beginTransmission(i);
//     if (Wire.endTransmission() == 0) {
//       Serial.print("  + 0x");
//       if (i < 16) Serial.print("0");
//       Serial.print(i, HEX);
//       if (i == 0x3C) Serial.print(" (OLED)");
//       if (i == 0x58) Serial.print(" (SGP30)");
//       Serial.println();
//     }
//   }
  
//   // Initialiser DHT22
//   Serial.println("\n--- DHT22 ---");
//   dht.begin();
//   Serial.println("DHT22 initialise");
  
//   // Initialiser OLED
//   Serial.println("\n--- OLED ---");
//   display.init();
//   display.flipScreenVertically();
//   display.setFont(ArialMT_Plain_10);
//   display.clear();
//   display.drawString(0, 0, "Initialisation...");
//   display.display();
//   Serial.println("OLED initialise");
  
//   // Initialiser SGP30
//   Serial.println("\n--- SGP30 ---");
//   bool sgp30_available = false;
  
//   // Tester 3 fois seulement
//   for (int i = 0; i < 3; i++) {
//     if (sgp_probe() == STATUS_OK) {
//       sgp30_available = true;
//       break;
//     }
//     Serial.println("Tentative detection SGP30...");
//     delay(500);
//   }
  
//   if (sgp30_available) {
//     Serial.println("SGP30 detecte");
    
//     u16 feature_set_version;
//     u8 product_type;
//     if (sgp_get_feature_set_version(&feature_set_version, &product_type) == STATUS_OK) {
//       Serial.print("Version: 0x");
//       Serial.println(feature_set_version, HEX);
//     }
    
//     if (sgp_iaq_init() == STATUS_OK) {
//       Serial.println("SGP30 initialise");
//     }
//   } else {
//     Serial.println("ATTENTION: SGP30 non detecte - CO2 desactive");
//     Serial.println("Verifiez les branchements du SGP30");
//   }
  
//   // Connexion WiFi
//   connectWiFi();
  
//   Serial.println("\n========================================");
//   Serial.println("   INITIALISATION TERMINEE");
//   Serial.println("========================================\n");
// }

// // ===============================================
// // LOOP
// // ===============================================
// void loop() {
//   // Récupérer l'heure actuelle
//   struct tm timeinfo;
//   char timeString[9] = "--:--:--";
//   char dateString[11] = "--/--/----";
  
//   if (getLocalTime(&timeinfo)) {
//     strftime(timeString, sizeof(timeString), "%H:%M:%S", &timeinfo);
//     strftime(dateString, sizeof(dateString), "%d/%m/%Y", &timeinfo);
//   }
  
//   // Lire température et humidité
//   float temperature = dht.readTemperature();
//   float humidity = dht.readHumidity();
  
//   // Lire CO2
//   u16 tvoc_ppb;
//   u16 co2_eq_ppm;
//   s16 err = sgp_measure_iaq_blocking_read(&tvoc_ppb, &co2_eq_ppm);
  
//   if (err != STATUS_OK) {
//     co2_eq_ppm = 0;
//   }
  
//   // Affichage Serial
//   Serial.println("========================================");
  
//   Serial.print("Date/Heure: ");
//   Serial.print(dateString);
//   Serial.print(" ");
//   Serial.println(timeString);
  
//   if (isnan(temperature) || isnan(humidity)) {
//     Serial.println("Erreur DHT22!");
//   } else {
//     Serial.print("Temperature: ");
//     Serial.print(temperature, 1);
//     Serial.println(" C");
    
//     Serial.print("Humidite: ");
//     Serial.print(humidity, 1);
//     Serial.println(" %");
//   }
  
//   Serial.print("CO2: ");
//   Serial.print(co2_eq_ppm);
//   Serial.println(" ppm");
  
//   Serial.print("WiFi: ");
//   if (WiFi.status() == WL_CONNECTED) {
//     Serial.print("Connecte (");
//     Serial.print(WiFi.RSSI());
//     Serial.println(" dBm)");
//   } else {
//     Serial.println("Deconnecte");
//   }
  
//   Serial.println("========================================\n");
  
//   // Affichage OLED
//   display.clear();
  
//   // Ligne 0: Heure
//   display.setFont(ArialMT_Plain_10);
//   display.drawString(0, 0, String(timeString) + " " + String(dateString));
  
//   // Ligne 1: Température
//   display.drawString(0, 15, "Temp:");
//   if (!isnan(temperature)) {
//     display.drawString(50, 15, String(temperature, 1) + " C");
//   } else {
//     display.drawString(50, 15, "---");
//   }
  
//   // Ligne 2: Humidité
//   display.drawString(0, 30, "Humid:");
//   if (!isnan(humidity)) {
//     display.drawString(50, 30, String(humidity, 1) + " %");
//   } else {
//     display.drawString(50, 30, "---");
//   }
  
//   // Ligne 3: CO2
//   display.drawString(0, 45, "CO2:");
//   display.drawString(50, 45, String(co2_eq_ppm) + " ppm");
  
//   display.display();
  
//   delay(1000);
// }

