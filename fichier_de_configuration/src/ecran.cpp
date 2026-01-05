// lib:	thingpulse/ESP8266 and ESP32 OLED driver for SSD1306 displays@^4.6.1

#include "globals.h"
#include <SSD1306Wire.h>
#include <Arduino.h>

#define SDA_PIN 8
#define SCL_PIN 9

// objet
SSD1306Wire display(0x3C, SDA_PIN, SCL_PIN);

// Fonction pour afficher les données sur l'écran
void displayData()
{
  display.clear();

  // Si WiFi pas connecté, afficher message de connexion
  if (!data.wifitask)
  {
    display.setFont(ArialMT_Plain_16);
    display.drawString(0, 10, "Connectez-vous");
    display.drawString(0, 30, "au reseau:");
    display.setFont(ArialMT_Plain_10);
    display.drawString(0, 50, "WiFi: ESP_015");
    display.display();
    return;
  }

  // Répartition uniforme sur 64px : 64/5 = 12.8px d'écart
  // Ligne 0: Heure (y=0)
  display.setFont(ArialMT_Plain_10);
  display.drawString(0, 0, data.time+ "  " + data.date);

  // Ligne 1: Température (y=13)
  display.drawString(0, 13, "Temp:");
  if (!isnan(data.temperature))
  {
    display.drawString(50, 13, String(data.temperature, 1) + " C");
  }
  else
  {
    display.drawString(50, 13, "---");
  }

  // Ligne 2: Humidité (y=26)
  display.drawString(0, 26, "Humid:");
  if (!isnan(data.humidity))
  {
    display.drawString(50, 26, String(data.humidity, 0) + " %");
  }
  else
  {
    display.drawString(50, 26, "---");
  }

  // Ligne 3: CO2 (y=39)
  display.drawString(0, 39, "CO2:");
  if (!isnan(data.co2))
  {
    display.drawString(50, 39, String(data.co2, 0) + " ppm");
  }
  else
  {
    display.drawString(50, 39, "---");
  }

  // Ligne 4: Compteur prochain envoi (y=52)
  display.drawString(0, 52, "Envoi:");
  if (data.envoie)
  {
    int minutes = data.nextSendSeconds / 60;
    int seconds = data.nextSendSeconds % 60;
    String countdown = String(minutes) + "m" + String(seconds) + "s";
    display.drawString(50, 52, countdown);
  }
  else
  {
    display.drawString(50, 52, "Pause");
  }

  display.display();
}

// fonction de la task displayData
void TaskDisplayData(void *pvParameters)
{
  data.displaytask = true;
  // initialiser l'écran
  Serial.println("\n--- OLED Display ---");
  if (display.init())
  {
    Serial.println("Ecran OLED initialise");
  }
  else
  {
    Serial.println("Echec de l'initialisation de l'ecran OLED");
  }
  display.flipScreenVertically();
  display.setFont(ArialMT_Plain_10);

  // boucle d'affichage
  for (;;)
  {
    displayData();
    vTaskDelay(pdMS_TO_TICKS(1000));
  }
}
