/*
  TP Git et Arduino - Partie 2 : capteur de lumiere + capteur DHT11
  Cablage :
    Capteur de lumiere : VCC -> 5V, GND -> GND, Signal -> A0
    DHT11              : VCC -> 5V, GND -> GND, Signal -> D2
  Bibliotheque requise : "DHT sensor library" (Adafruit)
    + sa dependance "Adafruit Unified Sensor".
  Affiche les mesures sur le moniteur serie (9600 bauds).
*/

#include <DHT.h>

#define PIN_LUMIERE A0
#define DHTPIN 2
#define DHTTYPE DHT11

DHT dht(DHTPIN, DHTTYPE);

void setup() {
  Serial.begin(9600);
  dht.begin();
  Serial.println("Capteurs prets (lumiere sur A0, DHT11 sur D2)");
}

void loop() {
  // Le DHT11 ne fournit pas plus d'une mesure par seconde : une mesure toutes les 2 s.
  delay(2000);

  // --- Capteur de lumiere ---
  int valeur = analogRead(PIN_LUMIERE);             // 0 a 1023 (convertisseur 10 bits)
  float tension = valeur * (5.0 / 1023.0);          // tension sur A0, en volts
  int pourcentage = map(valeur, 0, 1023, 0, 100);   // luminosite en %

  Serial.print("Lumiere : ");
  Serial.print(valeur);
  Serial.print(" (");
  Serial.print(tension, 2);
  Serial.print(" V, ");
  Serial.print(pourcentage);
  Serial.print(" %)");

  // --- Capteur DHT11 ---
  float humidite = dht.readHumidity();
  float temperature = dht.readTemperature();        // degres Celsius

  if (isnan(humidite) || isnan(temperature)) {
    Serial.println(" | Erreur de lecture du DHT11 (verifier le cablage sur D2)");
    return;
  }

  Serial.print(" | Temperature : ");
  Serial.print(temperature, 1);
  Serial.print(" C | Humidite : ");
  Serial.print(humidite, 0);
  Serial.println(" %");
}