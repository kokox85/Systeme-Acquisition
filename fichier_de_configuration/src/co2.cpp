// lib : 	seeed-studio/Grove SGP30_Gas_Sensor@^1.0.0

#include "globals.h"
#include <Arduino.h>
#include "sgp30.h"

#define SDA_PIN 8
#define SCL_PIN 9

// donner l'humidite absolue au SGP30 pour ameliorer la precision
void setSGP30Humidity()
{
  // Verifier que les donnees DHT sont valides
  if (isnan(data.temperature) || isnan(data.humidity) || data.humidity <= 0)
  {
    return; // Pas de compensation si donnees invalides
  }

  // Calculer l'humidite absolue (g/m³) a partir de T° et HR
  // Formule: AH = 216.7 × ((HR/100) × 6.112 × e^((17.62×T)/(243.12+T))) / (273.15+T)
  float absoluteHumidity = 216.7f * ((data.humidity / 100.0f) * 6.112f *
                                     exp((17.62f * data.temperature) / (243.12f + data.temperature)) /
                                     (273.15f + data.temperature));

  // Convertir en format SGP30 (8.8 fixed point: valeur × 256)
  uint32_t ah_scaled = (uint32_t)(absoluteHumidity * 256.0f);

  // Appliquer la compensation
  sgp_set_absolute_humidity(ah_scaled);
}

// Fonction pour colleter les données CO2
void collectCO2()
{

  u16 tvoc_ppb;
  u16 co2_eq_ppm;
  s16 err = sgp_measure_iaq_blocking_read(&tvoc_ppb, &co2_eq_ppm);

  if (err != STATUS_OK)
  {
    co2_eq_ppm = 0;
  }

  data.co2 = co2_eq_ppm;
}

// fonction de la task displayData
void TaskcollectCO2(void *pvParameters)
{
  // Initialiser SGP30
  Serial.println("\n--- SGP30 ---");
  bool sgp30_available = false;

  // Tester 3 fois seulement
  for (int i = 0; i < 3; i++)
  {
    if (sgp_probe() == STATUS_OK)
    {
      sgp30_available = true;
      break;
    }
    Serial.println("Tentative detection SGP30...");
    vTaskDelay(pdMS_TO_TICKS(500));
  }

  // regarde si le capteur est disponible
  if (sgp30_available)
  {
    data.co2task = true;
    Serial.println("SGP30 detecte");

    u16 feature_set_version;
    u8 product_type;
    if (sgp_get_feature_set_version(&feature_set_version, &product_type) == STATUS_OK)
    {
      Serial.print("Version: 0x");
      Serial.println(feature_set_version, HEX);
    }

    if (sgp_iaq_init() == STATUS_OK)
    {
      Serial.println("SGP30 initialise");
    }
  }
  else
  {
    Serial.println("ATTENTION: SGP30 non detecte - CO2 desactive");
    Serial.println("Verifiez les branchements du SGP30");
  }

  // Attendre que le DHT ait des donnees valides (priorite 3 > priorite 2)
  Serial.println("Attente des donnees DHT...");
  vTaskDelay(pdMS_TO_TICKS(3000));
  
  while (data.dhttask == false || isnan(data.temperature) || isnan(data.humidity))
  {
    vTaskDelay(pdMS_TO_TICKS(1000));
  }
  // boocle de collecte
  for (;;)
  {
    setSGP30Humidity();
    collectCO2();
    vTaskDelay(pdMS_TO_TICKS(1000));
  }
}
