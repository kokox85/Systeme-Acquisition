

#include "globals.h"
#include <Arduino.h>
#include <WiFi.h>
#include "esp_wpa2.h"

// // WiFi eduroam
// const char* ssid = "eduroam";
// const char* username = "splault";
// const char* password = "Ficelle.#36180.#";

// Configuration NTP
const char *ntpServer = "pool.ntp.org";
const long gmtOffset_sec = 3600;  // GMT+1 (France)
const int daylightOffset_sec = 0; // Pas d'heure d'été

void TaskWifi(void *pvParameters)
{
  Serial.println("\n--- Connexion WiFi eduroam ---");

  // Réinitialiser WiFi complètement
  WiFi.disconnect(true);
  delay(100);
  WiFi.mode(WIFI_AP_STA);
  delay(500);

  // Configuration WPA2 Enterprise
  esp_wifi_sta_wpa2_ent_set_identity((uint8_t *)data.username.c_str(), strlen(data.username.c_str()));
  esp_wifi_sta_wpa2_ent_set_username((uint8_t *)data.username.c_str(), strlen(data.username.c_str()));
  esp_wifi_sta_wpa2_ent_set_password((uint8_t *)data.password.c_str(), strlen(data.password.c_str()));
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
      strftime(dateBuffer, sizeof(dateBuffer), "%d/%m/%Y", &timeinfo);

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

  // Boucle infinie
  for (;;)
  {
    // Mettre à jour l'heure depuis l'horloge interne (PAS de requête NTP)
    struct tm timeinfo;
    if (getLocalTime(&timeinfo))
    {
      char timeBuffer[9];
      char dateBuffer[11];
      strftime(timeBuffer, sizeof(timeBuffer), "%H:%M:%S", &timeinfo);
      strftime(dateBuffer, sizeof(dateBuffer), "%d/%m/%Y", &timeinfo);

      data.time = String(timeBuffer);
      data.date = String(dateBuffer);
    }

    // Vérifier l'état de connexion WiFi toutes les heures
    static int counter = 0;
    if (counter++ >= 3600)
    {
      counter = 0;
      if (WiFi.status() != WL_CONNECTED)
      {
        Serial.println("WiFi deconnecte, tentative de reconnexion...");
        WiFi.disconnect();
        vTaskDelay(pdMS_TO_TICKS(1000));
        WiFi.begin(data.SSID);
      }
    }

    vTaskDelay(pdMS_TO_TICKS(1000));
  }
}
