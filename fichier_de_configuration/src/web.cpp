#include "globals.h"
#include <Arduino.h>
#include <WiFi.h>
#include <WebServer.h>
#include <LittleFS.h>

//port d'ecoute du serveur web
WebServer server(80);

// fonction pour configurer le point d'accès WiFi
void setupPointAcces()
{
  bool resultat = WiFi.softAP("ESP_015", "123456789");

  if (resultat == true)
  {
    Serial.println("Point d'accès créé avec succès !");
  }
  else
  {
    Serial.println("Échec de la création du WiFi.");
  }
}

// fonction pour recevoir les données du formulaire
void receptionDonnees()
{
  if (server.hasArg("ssid_input") && server.hasArg("password_input"))
  {
    data.SSID = server.arg("ssid_input");
    data.username = server.arg("username_input");
    data.password = server.arg("password_input");
    
    // Sauvegarder les identifiants de manière persistante
    if (saveCredentials())
    {
      Serial.println("Identifiants sauvegardes sur LittleFS");
    }
    else
    {
      Serial.println("Erreur sauvegarde identifiants");
    }
    Serial.println("Données reçues !");
    Serial.print("SSID : ");
    Serial.println(data.SSID);

    String pageReponse = "<h1>Configuration enregistrée !</h1>";
    pageReponse += "<p>SSID: " + data.SSID + "</p>";
    pageReponse += "<p><a href='/'>Retour au moniteur</a></p>";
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

void envoyerDonneesEnDirect()
{
  //On récupère les infos
  String ip = WiFi.localIP().toString();
  long temps = millis() / 1000;

  String json = "{";
  json += "\"connectionName\":\"" + WiFi.SSID() + "\",";
  json += "\"setup\":\"true\",";
  json += "\"ip\":\"" + ip + "\",";
  json += "\"uptime\":\"" + String(temps) + " s\",";
  json += "\"co2\":\"" + String(data.co2, 0) + " ppm\",";
  json += "\"temperature\":\"" + String(data.temperature, 1) + " °C\",";
  json += "\"humidity\":\"" + String(data.humidity, 0) + " %\"";
  json += "}";

  //On envoie
  server.send(200, "application/json", json);
}

// initialisation du serveur web
void serveur()
{
  server.on("/", siteWeb);
  server.on("/save", HTTP_POST, receptionDonnees);
  server.on("/data", HTTP_GET, envoyerDonneesEnDirect);
  
  // ⚠️ Route qui active l'envoi des données à l'API
  server.on("/trigger_envoi", HTTP_GET, []() {
    data.envoie = true;  // Active le flag
    Serial.println("Envoi des données vers l'API activé par le technicien !");
    server.send(200, "text/plain", "OK");
  });
  
  server.onNotFound([]() {
    server.send(404, "text/plain", "Erreur 404");
  });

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
  // boucle infinie pour maintenir la task active
  for (;;)
  {
    server.handleClient();
    vTaskDelay(pdMS_TO_TICKS(100));
  }
}