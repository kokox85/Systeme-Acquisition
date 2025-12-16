#include "globals.h"
#include <Arduino.h>
#include <WiFi.h>
// struct
Data data;

void setup()
{
  Serial.begin(115200);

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
    if (data.displaytask == false)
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

    if (data.displaytask == false)
    {
      // Creation de la task DisplayData
      xTaskCreate(
          TaskDisplayData,
          "Display Data Task",
          4096,
          NULL,
          1,
          NULL);
      vTaskDelay(pdMS_TO_TICKS(5000));
    }
    printf(String(data.temperature).c_str());
    printf("°C\n");
    printf(String(data.humidity).c_str());
    printf("%\n");
    printf(String(data.co2).c_str());
    printf("ppm\n");
  }

  

  // Serial.println("Scan en cours...");
  // int n = WiFi.scanNetworks();

  // if (n == 0) {
  //   Serial.println("Aucun réseau trouvé.");
  // } else {
  //   Serial.print(n);
  //   Serial.println(" réseaux trouvés :");
  //   for (int i = 0; i < n; ++i) {
  //     // Affiche le nom (SSID) et la puissance (RSSI)
  //     Serial.print(i + 1);
  //     Serial.print(": ");
  //     Serial.print(WiFi.SSID(i));
  //     Serial.print(" (");
  //     Serial.print(WiFi.RSSI(i));
  //     Serial.println(")");
  //     delay(10);
  //   }
  // }
  vTaskDelay(pdMS_TO_TICKS(1000));
}