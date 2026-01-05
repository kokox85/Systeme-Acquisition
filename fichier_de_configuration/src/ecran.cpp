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

  // Ligne 0: Heure
  display.setFont(ArialMT_Plain_10);
  display.drawString(0, 0, data.time + " " + data.date);

  // Ligne 1: Température
  display.drawString(0, 15, "Temp:");
  if (!isnan(data.temperature))
  {
    display.drawString(50, 15, String(data.temperature, 1) + " C");
  }
  else
  {
    display.drawString(50, 15, "---");
  }

  // Ligne 2: Humidité
  display.drawString(0, 30, "Humid:");
  if (!isnan(data.humidity))
  {
    display.drawString(50, 30, String(data.humidity, 0) + " %");
  }
  else
  {
    display.drawString(50, 30, "---");
  }

  // Ligne 3: CO2
  display.drawString(0, 45, "CO2:");
  if (!isnan(data.co2))
  {
    display.drawString(50, 45, String(data.co2, 0) + " ppm");
  }
  else
  {
    display.drawString(50, 45, "---");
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
