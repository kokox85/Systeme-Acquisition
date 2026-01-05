#include "globals.h"
#include <HTTPClient.h>
#include <ArduinoJson.h>
#include <WiFiClient.h>
#include <vector> // Nécessaire pour le stockage dynamique

// Structure pour stocker une mesure en attente d'envoi
struct MesureEnAttente {
    String nom;
    String valeur;
    String dateCapture;
    String localisation;
    String description;
    String nomsa;
};

// Limite de sécurité pour ne pas saturer la mémoire RAM de l'ESP32
const size_t MAX_BUFFER_SIZE = 2000; 

void TaskSendData(void *pvParameters)
{
    // Création du buffer en mémoire
    std::vector<MesureEnAttente> fileDAttente;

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
            vTaskDelay(pdMS_TO_TICKS(5000)); 
            continue;
        }

        // --- ÉTAPE 1 : CAPTURE ET STOCKAGE LOCAL ---
        
        // Préparation des données actuelles
        String noms[] = {"temp", "hum", "co2"};
        String descriptions[] = {"Releve temperature", "Releve humidite", "Releve CO2"};
        
        // On ajoute les 3 mesures dans la file d'attente
        for(int i = 0; i < 3; i++) {
            // Sécurité mémoire : si le buffer est trop plein, on supprime la plus vieille donnée
            if (fileDAttente.size() >= MAX_BUFFER_SIZE) {
                Serial.println("Buffer plein ! Suppression de la plus ancienne mesure.");
                fileDAttente.erase(fileDAttente.begin());
            }

            MesureEnAttente nouvelleMesure;
            nouvelleMesure.nom = noms[i];
            
            // Formatage spécifique selon les unités demandées
            if (i == 0) {
                // Température : xx.x °C (1 décimale)
                nouvelleMesure.valeur = String(data.temperature, 1);
            } else if (i == 1) {
                // Humidité : xx % (Entier)
                nouvelleMesure.valeur = String((int)data.humidity);
            } else {
                // CO2 : xxxx ppm (Entier)
                nouvelleMesure.valeur = String((int)data.co2);
            }

            // On fige la date MAINTENANT (pas au moment de l'envoi futur)
            // Format : YYYY-MM-DD hh:mm:ss (Concaténation avec espace)
            nouvelleMesure.dateCapture = data.date + " " + data.time; 
            nouvelleMesure.localisation = data.salle;
            nouvelleMesure.description = descriptions[i];
            nouvelleMesure.nomsa = data.nomsa;

            fileDAttente.push_back(nouvelleMesure);
        }

        Serial.printf("📦 Données en attente dans le buffer : %d\n", fileDAttente.size());


        // --- ÉTAPE 2 : TENTATIVE D'ENVOI DU BUFFER ---

        if(WiFi.status() == WL_CONNECTED)
        {
            // Tant qu'il y a des données dans la file, on essaie de les envoyer
            while (!fileDAttente.empty()) {
                
                // On regarde la plus vieille mesure (la première de la liste)
                MesureEnAttente m = fileDAttente.front();

                HTTPClient http;
                http.begin(data.serverUrl);
                
                http.addHeader("Content-Type", "application/json");
                http.addHeader("dbname", data.apiDbname);
                http.addHeader("username", data.apiUsername);
                http.addHeader("userpass", data.apiUserpass);

                // Construction du JSON avec les données stockées
                JsonDocument doc;
                doc["nom"] = m.nom;
                doc["valeur"] = m.valeur;
                doc["dateCapture"] = m.dateCapture;
                doc["localisation"] = m.localisation;  
                doc["description"] = m.description;
                doc["nomsa"] = m.nomsa;  
                
                String jsonString;
                serializeJson(doc, jsonString);
                
                Serial.println("Tentative envoi (" + m.dateCapture + ") - " + m.nom + " : " + m.valeur);

                int httpResponseCode = http.POST(jsonString);
                http.end();


                if(httpResponseCode > 0) {
                    Serial.printf("✅ Succès (Code: %d). Donnée retirée du buffer.\n", httpResponseCode);
                    // L'envoi a réussi, on supprime définitivement la donnée du buffer
                    fileDAttente.erase(fileDAttente.begin());
                } else {
                    Serial.printf("❌ Erreur d'envoi: %d. La donnée reste en mémoire.\n", httpResponseCode);
                    // Si ça échoue, on arrête d'essayer pour l'instant, on réessaiera au prochain cycle
                    break;
                }
                
                // Petite pause pour ne pas spammer l'API trop vite
                vTaskDelay(pdMS_TO_TICKS(500)); 
            }
        }
        else
        {
            Serial.println("⚠️ WiFi déconnecté. Les données sont conservées en mémoire.");
        }

        Serial.println("Pause de 6 minutes...");
        
        // Compteur dégressif de 360 secondes (6 minutes)
        data.nextSendSeconds = 360;
        for(int i = 360; i > 0; i--) {
            data.nextSendSeconds = i;
            vTaskDelay(pdMS_TO_TICKS(1000)); // 1 seconde
        }
    }
}