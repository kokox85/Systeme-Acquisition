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

  server.setContentLength(CONTENT_LENGTH_UNKNOWN);
  server.send(200, "text/html", "");

  while (file.available())
  {
    String ligne = file.readStringUntil('\n');

    // Remplacement IP
    ligne.replace("%IP_ADDR%", WiFi.localIP().toString());

    // Replacement status wifi
    if (WiFi.status() == WL_CONNECTED)
    {
      ligne.replace("%WIFI_STATUS%", "<b style='color:green'>Connecté (Eduroam)</b>");
      ligne.replace("%heure%", "<p>Heure actuelle : <strong>" + data.date + " " + data.time + "</strong></p>");
    }
    else if (WiFi.status() == WL_IDLE_STATUS && WiFi.getMode() == WIFI_AP_STA)
    {
      ligne.replace("%WIFI_STATUS%", "<b style='color:orange'>Connexion en cours...</b>");
    }
    else
    {
      ligne.replace("%WIFI_STATUS%", "<b style='color:red'>Non connecté</b>");
    }

    server.sendContent(ligne);
  }

  file.close();
}

void envoyerDonneesEnDirect()
{
  // 1. On récupère les infos
  String ip = WiFi.localIP().toString();
  long temps = millis() / 1000;

  String json = "{";
  json += "\"ip\":\"" + ip + "\",";
  json += "\"uptime\":\"" + String(temps) + " s\",";
  json += "\"co2\":\"" + String(data.co2, 0) + " ppm\",";
  json += "\"temperature\":\"" + String(data.temperature, 1) + " °C\",";
  json += "\"humidity\":\"" + String(data.humidity, 0) + " %\"";
  json += "}";

  // 3. On envoie
  server.send(200, "application/json", json);
}

// initialisation du serveur web
void serveur()
{
  server.on("/", siteWeb);
  server.on("/save", HTTP_POST, receptionDonnees);
  server.on("/data", HTTP_GET, envoyerDonneesEnDirect);
  server.onNotFound([]()
                    { server.send(404, "text/plain", "Erreur 404"); });

  server.begin();
  Serial.println("Serveur HTTP démarré !");
}

// task de gestion du point d'accès WiFi
void TaskPointAcces(void *pvParameters)
{
  // WiFi.mode(WIFI_AP_STA);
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