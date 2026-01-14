// lib:	thingpulse/ESP8266 and ESP32 OLED driver for SSD1306 displays@^4.6.1

#include "globals.h"
#include <SSD1306Wire.h>
#include <Arduino.h>

#define SDA_PIN 8
#define SCL_PIN 9

// Grove Dual Button - Pins (adaptez selon votre connexion Grove)
#define BUTTON_PIN 5  // Bouton 1 pour allumer/éteindre l'écran

// Variables pour la gestion du bouton
bool screenOn = true;           // État de l'écran (allumé par défaut)
bool lastButtonState = HIGH;    // État précédent du bouton (HIGH = non pressé avec pull-up)
unsigned long lastDebounceTime = 0;
const unsigned long debounceDelay = 50;  // Anti-rebond 50ms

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
  
  // Initialiser le bouton avec pull-up interne
  pinMode(BUTTON_PIN, INPUT_PULLUP);
  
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
    // Lecture du bouton avec anti-rebond
    bool currentButtonState = digitalRead(BUTTON_PIN);
    
    // Anti-rebond: détecter un front descendant stable (HIGH -> LOW)
    if (currentButtonState == LOW && lastButtonState == HIGH)
    {
      // Début d'un appui potentiel
      lastDebounceTime = millis();
    }
    else if (currentButtonState == LOW && lastButtonState == LOW)
    {
      // Bouton maintenu enfoncé, vérifier si le délai est écoulé
      if ((millis() - lastDebounceTime) > debounceDelay)
      {
        // Appui confirmé stable, basculer l'écran
        screenOn = !screenOn;
        
        if (screenOn)
        {
          display.displayOn();
        }
        else
        {
          display.displayOff();
        }
        
        // Attendre le relâchement du bouton pour éviter de basculer plusieurs fois
        while (digitalRead(BUTTON_PIN) == LOW)
        {
          vTaskDelay(pdMS_TO_TICKS(10));
        }
      }
    }
    
    lastButtonState = currentButtonState;
    
    // Mettre à jour l'affichage seulement si l'écran est allumé
    if (screenOn)
    {
      displayData();
    }
    
    vTaskDelay(pdMS_TO_TICKS(100));  // Réduire le délai pour meilleure réactivité du bouton
  }
}
