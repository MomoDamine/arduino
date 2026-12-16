
#include <DHT.h>

// Configuration du capteur DHT11
#define DHTPIN 2
#define DHTTYPE DHT11

// Création de l'objet pour le capteur DHT11
DHT dht(DHTPIN, DHTTYPE);

// Broche du capteur de lumière
const int capteurLumiere = A0;

// Définition du seuil de luminosité
const int seuil = 500;

// Fonction exécutée une seule fois au démarrage
void setup() {

  // Initialisation de la communication série
  Serial.begin(9600);

  // Démarrage du capteur DHT11
  dht.begin();

}

// Fonction exécutée en boucle
void loop() {

  // Lecture de la valeur du capteur de lumière
  int valeurLumiere = analogRead(capteurLumiere);

  // Vérification du seuil de luminosité
  if (valeurLumiere < seuil) {

    // Afficher 1 si la lumière est détectée
    Serial.println(1);

  } else {

    // Afficher 0 si la lumière n'est pas détectée
    Serial.println(0);

  }

  // Lecture de la température en degrés Celsius
  float temperature = dht.readTemperature();

  // Lecture du taux d'humidité en pourcentage
  float humidite = dht.readHumidity();

  // Vérification des données du DHT11
  if (isnan(temperature) || isnan(humidite)) {

    // Affichage d'un message en cas d'erreur
    Serial.println("Erreur de lecture du DHT11");

  } else {

    // Affichage de la température
    Serial.print("Temperature : ");
    Serial.print(temperature);
    Serial.println(" °C");

    // Affichage de l'humidité
    Serial.print("Humidite : ");
    Serial.print(humidite);
    Serial.println(" %");

  }

  // Séparation entre les mesures
  Serial.println("----------------------");

  // Attendre 2 secondes avant la prochaine lecture
  delay(2000);

}

