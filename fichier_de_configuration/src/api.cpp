#include "globals.h"
#include <HTTPClient.h>
#include <ArduinoJson.h>
#include <WiFiClient.h>

void TaskSendData(void *pvParameters)
{
    // Ajout d'un délai pour éviter le crash WDT
    while(data.envoie == false) {
        vTaskDelay(pdMS_TO_TICKS(1000)); // Pause de 1 seconde
    }

    Serial.println("Envoi API activé");

    for(;;)
    {
        // Vérifier si l'envoi est autorisé par le technicien
        if(data.envoie == false) {
            Serial.println("⏸Envoi en attente de validation du technicien...");
            vTaskDelay(pdMS_TO_TICKS(5000)); // Vérifier toutes les 5 secondes
            continue;
        }

        if(WiFi.status() == WL_CONNECTED)
        {
            // Liste des types de mesures à envoyer
            String noms[] = {"temp", "hum", "co2"};
            String descriptions[] = {"Releve temperature", "Releve humidite", "Releve CO2"};
            float valeurs[] = {data.temperature, data.humidity, (float)data.co2};

            for(int i = 0; i < 3; i++) {
                HTTPClient http;
                http.begin(data.serverUrl);
                
                http.addHeader("Content-Type", "application/json");
                http.addHeader("dbname", data.apiDbname);
                http.addHeader("username", data.apiUsername);
                http.addHeader("userpass", data.apiUserpass);

                // Construction du JSON
                JsonDocument doc;
                doc["nom"] = noms[i];
                doc["valeur"] = String(valeurs[i], 1);
                doc["dateCapture"] = data.date + " " + data.time;
                doc["localisation"] = data.salle;  
                doc["description"] = descriptions[i];
                doc["nomsa"] = data.nomsa;  
                
                String jsonString;
                serializeJson(doc, jsonString);
                
                Serial.println("📤 Envoi " + noms[i] + ":");
                Serial.println(jsonString);
                
                int httpResponseCode = http.POST(jsonString);
                
                if(httpResponseCode > 0) {
                    String response = http.getString();
                    Serial.printf("Code HTTP: %d\n", httpResponseCode);
                    Serial.println("Réponse: " + response);
                } else {
                    Serial.printf("Erreur d'envoi: %d\n", httpResponseCode);
                }
                
                http.end();
                vTaskDelay(pdMS_TO_TICKS(1000));
            }
        }
        else
        {
            Serial.println("WiFi déconnecté");
        }

        Serial.println("Pause de 6 minutes...");
        vTaskDelay(pdMS_TO_TICKS(360000)); // Pause de 6 minutes
    }
}