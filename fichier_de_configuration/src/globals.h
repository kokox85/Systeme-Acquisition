#ifndef GLOBALS_H
#define GLOBALS_H

#include <Arduino.h>

// Structure pour stocker les données des capteurs et l'heure
struct Data {
    float temperature = 0.0;
    float humidity = 0.0;
    float co2 = 0.0;
    String time = "00:00:00";
    String date = "01/01/2000";
    String SSID = "";
    String username = "";
    String password = "";
    bool wifitask = false;
    bool displaytask = false;
    bool co2task = false;
    bool dhttask = false;
    bool envoie = false;
};

extern Data data;

// task disponibles
void TaskcollectDHT(void *pvParameters);
void TaskcollectCO2(void *pvParameters);
void TaskDisplayData(void *pvParameters);
void TaskWifi(void *pvParameters);
void TaskPointAcces(void *pvParameters);

#endif // GLOBALS_H