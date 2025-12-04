#include "globals.h"
#include <Arduino.h>

//struct
Data data;


void setup() {
  Serial.begin(115200);

  // Creation de la task collectCO2
  xTaskCreate(
    TaskcollectCO2,
    "collect CO2 Task",
    4096,   
    NULL,
    1,
    NULL
  );

  // Creation de la task collectDHT
  xTaskCreate(
    TaskcollectDHT,
    "collect DHT Task",
    4096,   
    NULL,
    1,
    NULL
  );

  // Creation de la task DisplayData
  xTaskCreate(
    TaskDisplayData,
    "Display Data Task",
    4096,   
    NULL,
    2,
    NULL
  );

  xTaskCreate(
    TaskWifi,
    "WiFi Task",
    4096,   
    NULL,
    1,
    NULL
  );

}

void loop() {
  // Laisser le watchdog se réinitialiser
  vTaskDelay(pdMS_TO_TICKS(1000));
}