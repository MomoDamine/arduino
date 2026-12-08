
// On importe la bibliothèque nécessaire pour utiliser le capteur DHT11
#include <DHT.h>

// On indique que le signal du DHT11 est connecté à la broche numérique 2
#define DHTPIN 2

// On précise le modèle du capteur utilisé : DHT11
#define DHTTYPE DHT11

// On crée un objet DHT pour communiquer avec le capteur
DHT dht(DHTPIN, DHTTYPE);

// On définit la broche analogique A0 pour le capteur de lumière
const int capteurLumiere = A0;

// On définit le seuil de luminosité à 500
int seuil = 500;

// La fonction setup s'exécute une seule fois au démarrage
void setup() {

  // On démarre la communication entre Arduino et l'ordinateur à 9600 bauds
  Serial.begin(9600);

  // On initialise le capteur DHT11 pour commencer les mesures
  dht.begin();
}

// La fonction loop se répète en continu
void loop() {

  // On récupère la valeur de luminosité du capteur branché sur A0
  int luminosite = analogRead(capteurLumiere);

  // On vérifie si la luminosité dépasse le seuil de 500
  if (luminosite > seuil) {

    // Si la valeur dépasse 500, on affiche 1 car il y a de la lumière
    Serial.println("Luminosite : 1 (Lumiere detectee)");

  }
  else {

    // Si la valeur ne dépasse pas 500, on affiche 0 car il n'y a pas assez de lumière
    Serial.println("Luminosite : 0 (Pas de lumiere)");

  }

  // On récupère la température mesurée par le DHT11 en degrés Celsius
  float temperature = dht.readTemperature();

  // On récupère le taux d'humidité mesuré par le DHT11 en pourcentage
  float humidite = dht.readHumidity();

  // On vérifie si l'une des deux mesures a échoué
  if (isnan(temperature) || isnan(humidite)) {

    // Si une erreur est détectée, on affiche un message d'erreur
    Serial.println("Erreur de lecture du DHT11");

  }
  else {

    // On affiche le texte Temperature
    Serial.print("Temperature : ");

    // On affiche la valeur de la température
    Serial.print(temperature);

    // On affiche l'unité de mesure en degrés Celsius
    Serial.println(" °C");

    // On affiche le texte Humidite
    Serial.print("Humidite : ");

    // On affiche la valeur du taux d'humidité
    Serial.print(humidite);

    // On affiche le symbole pourcentage et on passe à la ligne
    Serial.println(" %");

  }

  // On affiche une ligne de séparation entre chaque série de mesures
  Serial.println("----------------------");

  // On attend 500 ms avant de recommencer les mesures
  delay(500);
}
