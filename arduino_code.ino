
// On importe les bibliothèques nécessaires
#include <DHT.h>
#include <SoftwareSerial.h>

// Configuration du capteur DHT11
#define DHTPIN 2
#define DHTTYPE DHT11

// On crée un objet DHT
DHT dht(DHTPIN, DHTTYPE);

// On définit la broche du capteur de lumière
const int capteurLumiere = A0;

// On définit le seuil de luminosité
int seuil = 500;

// Configuration du module XBee
// D9 = réception Arduino (RX)
// D5 = transmission Arduino (TX)
SoftwareSerial xbee(9, 5);

// La fonction setup s'exécute une seule fois
void setup() {

  // On démarre la communication avec l'ordinateur
  Serial.begin(9600);

  // On démarre la communication avec le XBee
  xbee.begin(9600);

  // On initialise le capteur DHT11
  dht.begin();

  Serial.println("Initialisation des capteurs et du XBee");
}

// La fonction loop se répète en continu
void loop() {

  // Lecture du capteur de luminosité
  int luminosite = analogRead(capteurLumiere);

  // On détermine si la lumière est détectée
  int etatLumiere;

  if (luminosite > seuil) {

    etatLumiere = 0;

  }
  else {

    etatLumiere = 1;

  }

  // Lecture de la température
  float temperature = dht.readTemperature();

  // Lecture de l'humidité
  float humidite = dht.readHumidity();

  // Vérification des mesures du DHT11
  if (isnan(temperature) || isnan(humidite)) {

    Serial.println("Erreur de lecture du DHT11");

    xbee.println("ERREUR_CAPTEUR");

  }
  else {

    // Affichage de la luminosité
    Serial.print("Luminosite : ");
    Serial.println(etatLumiere);

    // Affichage de la température
    Serial.print("Temperature : ");
    Serial.print(temperature);
    Serial.println(" °C");

    // Affichage de l'humidité
    Serial.print("Humidite : ");
    Serial.print(humidite);
    Serial.println(" %");

    // Création du message à transmettre
    String message = "";

    message += "Temperature:";
    message += temperature;

    message += ",Humidite:";
    message += humidite;

    message += ",Luminosite:";
    message += etatLumiere;

    // Envoi des données au XBee
    xbee.println(message);

    // Affichage du message transmis
    Serial.println("Donnees envoyees au XBee :");
    Serial.println(message);

  }

  // Séparation entre les mesures
  Serial.println("----------------------");

  // Attente de 1 seconde
  delay(1000);
}

