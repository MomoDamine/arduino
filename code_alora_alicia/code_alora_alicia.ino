
#include "DHT.h"                  // Inclusion de la bibliothèque DHT pour gérer le capteur de température et d'humidité

#define DHTPIN 2                  // Définition de la broche (pin) Arduino connectée au capteur DHT11 (ici la broche 2)
#define DHTTYPE DHT11             // Définition du type de capteur utilisé, le DHT11
#define LIGHTPIN A0                // Définition de la broche numérique connectée au capteur de luminosité (ici la broche A0)

DHT dht(DHTPIN, DHTTYPE);         // Initialisation de l'objet DHT avec la broche et le modèle choisis

void setup() {
  Serial.begin(9600);             // Initialisation de la communication série à 9600 bauds pour afficher les données sur l'ordinateur
  Serial.println(F("Test du capteur DHT11 et du capteur de luminosité !")); // Affichage d'un message de démarrage dans le moniteur série

  dht.begin();                    // Démarrage du capteur DHT
  pinMode(LIGHTPIN, INPUT);       // Configuration de la broche du capteur de luminosité en mode entrée (pour lire un signal numérique 0 ou 1)
}

void loop() {
  delay(2000);                    // Pause de 2 secondes (le DHT11 est lent, il faut laisser un délai d'au moins 2s entre chaque lecture)

  float h = dht.readHumidity();   // Lecture de l'humidité et stockage de la valeur dans la variable 'h'
  float t = dht.readTemperature();// Lecture de la température en Celsius et stockage dans la variable 't'
  int lumiere = !digitalRead(LIGHTPIN); // Lecture de l'état du capteur de luminosité (1 s'il y a de la lumière, 0 s'il n'y en a pas selon le seuil), "!" pour pouvoir inverser les valeurs parce qu'il nous affichait le 0 pour la lumière et le 1 pour sans lumière

  if (isnan(h) || isnan(t)) {     // Vérification si la lecture a échoué (si les valeurs retournées ne sont pas des nombres)
    Serial.println(F("Erreur de lecture du capteur DHT !")); // Affichage d'un message d'erreur en cas de problème de câblage
    return;                       // Arrêt de la fonction loop pour recommencer au prochain cycle
  }

  Serial.print(F("Humidite: "));  // Affichage du texte "Humidite: " dans le moniteur série
  Serial.print(h);                // Affichage de la valeur numérique de l'humidité
  Serial.print(F("%  Temperature: ")); // Affichage du texte pour introduire la température
  Serial.print(t);                // Affichage de la valeur numérique de la température
  Serial.print(F("°C  Lumiere: ")); // Affichage du texte pour introduire l'état de la luminosité
  Serial.println(lumiere);        // Affichage de la valeur 1 ou 0 de la luminosité et saut à la ligne suivante
}