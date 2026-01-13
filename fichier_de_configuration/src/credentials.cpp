#include "globals.h"
#include <LittleFS.h>

// Sauvegarde les identifiants WiFi dans /wifi.cfg
bool saveCredentials()
{
  File f = LittleFS.open("/wifi.cfg", "w");
  if (!f)
  {
    Serial.println("[LittleFS] ouverture /wifi.cfg en ecriture a echoue");
    return false;
  }

  f.println(data.SSID);
  f.println(data.username);
  f.println(data.password);
  f.close();

  Serial.println("[LittleFS] Identifiants sauvegardes");
  return true;
}

// Charge les identifiants depuis /wifi.cfg
bool loadCredentials()
{
  if (!LittleFS.exists("/wifi.cfg"))
  {
    Serial.println("[LittleFS] /wifi.cfg absent");
    return false;
  }

  File f = LittleFS.open("/wifi.cfg", "r");
  if (!f)
  {
    Serial.println("[LittleFS] ouverture /wifi.cfg en lecture a echoue");
    return false;
  }

  String ssid = f.readStringUntil('\n'); ssid.trim();
  String username = f.readStringUntil('\n'); username.trim();
  f.println(data.password);
  String password = f.readStringUntil('\n'); password.trim();
  f.close();

  if (ssid.length() > 0) data.SSID = ssid;
  if (username.length() > 0) data.username = username;
  if (password.length() > 0) data.password = password;

  Serial.print("[LittleFS] Lecture fichier: SSID='"); Serial.print(data.SSID);
  Serial.print("' username='"); Serial.print(data.username);
  Serial.print("' pwd_len="); Serial.println(data.password.length());

  return true;
}
