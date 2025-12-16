////lib:adafruit/DHT sensor library@^1.4.6
////lib:adafruit/Adafruit Unified Sensor@^1.1.14

#include "globals.h"
#include <Arduino.h>
#include <DHT.h>

#define DHTPIN 4
#define DHTTYPE DHT22

// objet
DHT dht(DHTPIN, DHTTYPE);

// Fonction pour colleter les données DHT
void collectDHT()
{
  data.temperature = dht.readTemperature();
  data.humidity = dht.readHumidity();
}

// fonction de la task displayData
void TaskcollectDHT(void *pvParameters)
{
  data.dhttask = true;
  // Initialiser DHT22
  Serial.println("\n--- DHT22 ---");
  dht.begin();
  Serial.println("DHT22 initialise");

  // boocle de collecte
  for (;;)
  {
    collectDHT();
    vTaskDelay(pdMS_TO_TICKS(1000));
  }
}
