#include <DHT.h>                 // Bibliothèque pour le DHT11

#define DHTPIN 2                 // Signal du DHT11 sur D2
#define DHTTYPE DHT11            // Modèle du capteur : DHT11
const int PIN_LUMIERE = A0;      // Signal du capteur de lumière sur A0
const int SEUIL = 500;           // Seuil de détection (0 à 1023) : À RÉGLER selon vos valeurs

DHT dht(DHTPIN, DHTTYPE);        // Crée l'objet capteur DHT11

void setup() {
  Serial.begin(9600);            // Moniteur série à 9600 bauds
  dht.begin();                   // Démarre le DHT11
  delay(2000);                   // Laisse le DHT11 se stabiliser
}

void loop() {
  int lumiere = analogRead(PIN_LUMIERE);      // Valeur brute de la lumière (0 à 1023)
  float humidite = dht.readHumidity();        // Humidité en %
  float temperature = dht.readTemperature();  // Température en °C

  Serial.print("Lumiere : ");
  if (lumiere > SEUIL) Serial.print("detectee");       // Au-dessus du seuil
  else Serial.print("non detectee");                   // En dessous du seuil
  Serial.print(" (");
  Serial.print(lumiere);                               // Valeur brute pour régler le seuil
  Serial.print(")  |  Temperature : ");
  if (isnan(temperature)) Serial.print("erreur");      // Lecture ratée
  else Serial.print(temperature);                      // Valeur en °C
  Serial.print(" C  |  Humidite : ");
  if (isnan(humidite)) Serial.print("erreur");         // Lecture ratée
  else Serial.print(humidite);                         // Valeur en %
  Serial.println(" %");                                // Fin de ligne

  delay(2000);                                         // Une mesure toutes les 2 s
}