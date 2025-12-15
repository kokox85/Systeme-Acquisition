#include "globals.h"
#include <Arduino.h>
#include <WiFi.h>
#include <WebServer.h>
#include <LittleFS.h>


// port d'ecoute du serveur web
WebServer server(80);


// fonction pour configurer le point d'accès WiFi
void setupPointAcces()
{
    bool resultat = WiFi.softAP("ESP_015", "123456789");

    if(resultat == true) 
    {
    Serial.println("Point d'accès créé avec succès !");
    } 
    else 
    {
    Serial.println("Échec de la création du WiFi.");
    }
}

// fonction pour recevoir les données du formulaire
void receptionDonnees() {
  
  if (server.hasArg("ssid_input") && server.hasArg("password_input")) 
  {
    data.SSID = server.arg("ssid_input");
    data.username = server.arg("username_input");
    data.password = server.arg("password_input");
    Serial.println("Données reçues !");
    Serial.print("SSID : "); 
    Serial.println(data.SSID);
    Serial.print("PASS : "); 
    Serial.println(data.password);

    String pageReponse = "<h1>Bien recu !</h1><p>SSID: " + data.SSID + "</p><a href='/'>Retour</a>";
    server.send(200, "text/html", pageReponse);

  } 
  else 
  {
    server.send(400, "text/plain", "Erreur : Données manquantes");
  }
}


void siteWeb()
{
    File file = LittleFS.open("/index.html", "r");
    if (!file) 
    {
        Serial.println("Erreur : Impossible de lire index.html !");
        server.send(404, "text/plain", "Fichier introuvable");
        return;
    }
    server.streamFile(file, "text/html");
    file.close();
}

// initialisation du serveur web
void serveur()
{
    server.on("/", siteWeb);
    server.on("/save", HTTP_POST, receptionDonnees);
    server.onNotFound([]() { server.send(404, "text/plain", "Erreur 404"); });

    server.begin(); 
    Serial.println("Serveur HTTP démarré !");
}



// task de gestion du point d'accès WiFi
void TaskPointAcces(void *pvParameters)
{
    LittleFS.begin(true);

    setupPointAcces();

    serveur();

    Serial.print("Adresse IP pour se connecter : ");
    Serial.println(WiFi.softAPIP());
    //boucle infinie pour maintenir la task active
    for (;;)
    {
        server.handleClient();
        vTaskDelay(pdMS_TO_TICKS(100)); 
    }
}