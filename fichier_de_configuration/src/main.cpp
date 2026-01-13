#include "globals.h"
#include <Arduino.h>
#include <WiFi.h>
#include <LittleFS.h>
// struct
Data data;

void setup()
{
  Serial.begin(115200);

  // Charger les identifiants persistants (s'ils existent)
  if (loadCredentials())
  {
    Serial.println("Identifiants WiFi charges depuis LittleFS");
  }
  else
  {
    Serial.println("Aucun identifiants WiFi trouves dans LittleFS");
  }

  // Creation de la task DisplayData dès le démarrage
  xTaskCreate(
      TaskDisplayData,
      "Display Data Task",
      4096,
      NULL,
      1,
      NULL);

  // Creation de la task PointAcces
  xTaskCreate(
      TaskPointAcces,
      "Point Acces Task",
      4096,
      NULL,
      4,
      NULL);
}

void loop()
{
  if (data.SSID != "" and data.username != "" and data.password != "" and data.wifitask == false)
  {
    // Creation de la task Wifi
    xTaskCreate(
        TaskWifi,
        "WiFi Task",
        4096,
        NULL,
        1,
        NULL);
        vTaskDelay(pdMS_TO_TICKS(10000));
  }
  if (data.wifitask == true)
  {
    if (data.dhttask == false)
    {
      // Creation de la task collectDHT
      xTaskCreate(
          TaskcollectDHT,
          "collect DHT Task",
          4096,
          NULL,
          3,
          NULL);
      vTaskDelay(pdMS_TO_TICKS(5000));
    }

    if (data.co2task == false)
    {
      // Creation de la task collectCO2
      xTaskCreate(
          TaskcollectCO2,
          "collect CO2 Task",
          4096,
          NULL,
          2,
          NULL);
      vTaskDelay(pdMS_TO_TICKS(5000));
    }

    // Task DisplayData déjà créée au démarrage

    if (data.sendtask == false)
    {
      // Creation de la task SendData
      xTaskCreate(
          TaskSendData,
          "Send Data Task",
          8192,
          NULL,
          1,
          NULL);
      data.sendtask = true;
      vTaskDelay(pdMS_TO_TICKS(5000));
    }
  }

  vTaskDelay(pdMS_TO_TICKS(1000));
}