#ifndef GLOBALS_H
#define GLOBALS_H

#include <Arduino.h>

// Structure pour stocker les données des capteurs et l'heure
struct Data {
    float temperature = 0.0;
    float humidity = 0;
    float co2 = 0.0;
    String time = "00:00:00";
    String date = "01-01-2000";
    String SSID = "";
    String username = "";
    String password = "";
    String salle = "Secretariat";   
    String nomsa = "ESP-015";
    bool sendtask = false;
    bool wifitask = false;
    bool displaytask = false;
    bool co2task = false;
    bool dhttask = false;
    bool envoie = false;
    bool connect = true;
    int nextSendSeconds = 360; // Compteur pour le prochain envoi (en secondes)

    String serverUrl = "https://sae34.k8s.iut-larochelle.fr/api/captures"; 
    String apiDbname = "sae34bdl2eq1";    
    String apiUsername = "l2eq1";           
    String apiUserpass = "Bemvat-taxxoj-1jyrbi";  
};

extern Data data;

// task disponibles
void TaskcollectDHT(void *pvParameters);
void TaskcollectCO2(void *pvParameters);
void TaskDisplayData(void *pvParameters);
void TaskWifi(void *pvParameters);
void TaskPointAcces(void *pvParameters);
void TaskSendData(void *pvParameters); 

// Fonctions de persistance des identifiants WiFi (déplacées depuis credentials.h)
bool saveCredentials();
bool loadCredentials();

#endif // GLOBALS_H