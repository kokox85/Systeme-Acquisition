

#include "globals.h"
#include <Arduino.h>
#include <WiFi.h>
#include "esp_wpa2.h"

// Configuration NTP
const char *ntpServer = "pool.ntp.org";
const long gmtOffset_sec = 3600;  // GMT+1 (France)
const int daylightOffset_sec = 0; // Pas d'heure d'été

void TaskWifi(void *pvParameters)
{
  Serial.println("\n--- Connexion WiFi eduroam ---");

  // Debug: afficher les identifiants chargés
  Serial.print("[WifiTask] Donnees chargees: SSID='"); Serial.print(data.SSID); Serial.print("' username='"); Serial.print(data.username); Serial.print("' pwd_len="); Serial.println(data.password.length());

  // Réinitialiser WiFi complètement
  // Réinitialiser WiFi (ne pas effacer les credentials persistants)
  WiFi.disconnect();
  delay(100);
  WiFi.mode(WIFI_AP_STA);
  WiFi.setAutoReconnect(true);
  delay(500);

  // Configuration WPA2 Enterprise
  esp_wifi_sta_wpa2_ent_set_identity((uint8_t *)data.username.c_str(), data.username.length());
  esp_wifi_sta_wpa2_ent_set_username((uint8_t *)data.username.c_str(), data.username.length());
  esp_wifi_sta_wpa2_ent_set_password((uint8_t *)data.password.c_str(), data.password.length());
  esp_wifi_sta_wpa2_ent_enable();

  WiFi.begin(data.SSID);
  Serial.print("SSID: ");
  Serial.println(data.SSID);
  Serial.print("Username: ");
  Serial.println(data.username);

  Serial.print("Connexion en cours");
  int attempts = 0;
  while (WiFi.status() != WL_CONNECTED && attempts < 40)
  {
    delay(500);
    Serial.print(".");
    if (attempts % 10 == 0)
    {
      Serial.print(" status="); Serial.print(WiFi.status());
    }
    attempts++;
  }
  Serial.println();

  if (WiFi.status() == WL_CONNECTED)
  {
    data.wifitask = true;

    Serial.println("WiFi connecte!");
    Serial.print("IP: ");
    Serial.println(WiFi.localIP());

    // Synchroniser l'heure via NTP
    Serial.println("\n--- Synchronisation NTP ---");
    configTime(gmtOffset_sec, daylightOffset_sec, ntpServer);
    Serial.println("Recuperation de l'heure...");
    vTaskDelay(pdMS_TO_TICKS(2000));

    struct tm timeinfo;
    if (getLocalTime(&timeinfo))
    {
      char timeBuffer[9];
      char dateBuffer[11];
      strftime(timeBuffer, sizeof(timeBuffer), "%H:%M:%S", &timeinfo);
      strftime(dateBuffer, sizeof(dateBuffer), "%Y-%m-%d", &timeinfo);

      // Mettre à jour la structure Data
      data.time = String(timeBuffer);
      data.date = String(dateBuffer);

      Serial.print("Heure NTP: ");
      Serial.print(data.date);
      Serial.print(" ");
      Serial.println(data.time);
    }
    else
    {
      Serial.println("Erreur recuperation heure NTP");
    }
  }
  else
  {
    Serial.print("Erreur connexion WiFi (Code: ");
    Serial.print(WiFi.status());
    Serial.println(")");
    Serial.println("WL_IDLE_STATUS=0, WL_NO_SSID_AVAIL=1, WL_SCAN_COMPLETED=2");
    Serial.println("WL_CONNECTED=3, WL_CONNECT_FAILED=4, WL_CONNECTION_LOST=5");
    Serial.println("WL_DISCONNECTED=6");
  }

  static unsigned long lastReconnectAttempt = 0;
  const unsigned long reconnectInterval = 360000;
  static bool isReconnecting = false;

  // Boucle infinie
  for (;;)
  {
    // Mise à jour de l'heure depuis l'horloge interne
    struct tm timeinfo;
    if (getLocalTime(&timeinfo))
    {
      char timeBuffer[9];
      char dateBuffer[11];
      strftime(timeBuffer, sizeof(timeBuffer), "%H:%M:%S", &timeinfo);
      strftime(dateBuffer, sizeof(dateBuffer), "%Y-%m-%d", &timeinfo);
      data.time = String(timeBuffer);
      data.date = String(dateBuffer);
    }

    // Gestion de la reconnexion
    unsigned long now = millis();
    
    if (WiFi.status() == WL_CONNECTED)
    {
      if (!data.connect)
      {
        Serial.println("[WiFi] Reconnexion reussie !");
        Serial.print("IP: ");
        Serial.println(WiFi.localIP());
        
        configTime(gmtOffset_sec, daylightOffset_sec, ntpServer);
        
        data.connect = true;
        data.wifitask = true;
        isReconnecting = false;
        lastReconnectAttempt = 0;
      }
    }
    else
    {
      data.connect = false;
      data.wifitask = false;
      
      // Tenter une reconnexion si : pas déjà en cours ET (1ère fois OU 6 min écoulées)
      if (!isReconnecting && (lastReconnectAttempt == 0 || (now - lastReconnectAttempt >= reconnectInterval)))
      {
        Serial.println("[WiFi] Connexion perdue. Tentative de reconnexion...");
        lastReconnectAttempt = now;
        isReconnecting = true;
        // Réappliquer les paramètres WPA2-Enterprise (au cas où ils auraient été perdus)
          Serial.print("[WiFi] Reappliquer identifiants: SSID='"); Serial.print(data.SSID); Serial.print("' username='"); Serial.print(data.username); Serial.print("' pwd_len="); Serial.println(data.password.length());
          esp_wifi_sta_wpa2_ent_set_identity((uint8_t *)data.username.c_str(), data.username.length());
          esp_wifi_sta_wpa2_ent_set_username((uint8_t *)data.username.c_str(), data.username.length());
          esp_wifi_sta_wpa2_ent_set_password((uint8_t *)data.password.c_str(), data.password.length());
        esp_wifi_sta_wpa2_ent_enable();

        // Forcer une nouvelle connexion propre
        WiFi.disconnect();
        delay(100);
        WiFi.begin(data.SSID);
        Serial.println("[WiFi] Reapplique identifiants et appele WiFi.begin()");
      }
      
      if (isReconnecting && (now - lastReconnectAttempt > 30000))
      {
        Serial.println("[WiFi] Timeout : La borne ne repond pas. Prochain essai dans 6 min.");
        isReconnecting = false;
      }
    }

    vTaskDelay(pdMS_TO_TICKS(1000));
  }
}
