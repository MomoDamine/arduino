
#include <DHT11.h>
//on appelle la bibliothèque du dht11 télechargée au préalable
const int LUMIERE= A0;
//le capteur de lumière est analogique donc on l'initialise sur une broche analogique et on veu tle sortir en constante
DHT11 dht11(2);
//on affecte notre capteur dht11 à la broche digitale 2
void setup() {
  
    Serial.begin(9600);
 // on coordonne la communication entre arduino et le PC sur une fréquence commune(9600)
    
}

void loop() {
    int temperature;
    int humidite;
    int valeur = analogRead(LUMIERE);
//on initialise nos 3 valeurs recherchés
  
    int resultat = dht11.readTemperatureHumidity(temperature, humidite);
//on appelle la fonction lié a la bibliothèque du dht11 qui detecte directement 
    
    
        Serial.print("Temperature: ");
        Serial.print(temperature);
        Serial.print(" °C\tHumidité: ");
        Serial.print(humidite);
        Serial.print(" %");
         Serial.print("\tLUMIERE: ");
         //on utulise serial.print pour afficher nos valeurs sur le moniteur serie
        if(valeur<=500){
            //on prends un seuil apres avouir reglé le potentiomètre pour avoir 1 si on a de la lumière et 0 si il n'y en a pas
        Serial.println("1");
        }else{
            Serial.println("0");
        }
        
         delay(1000);
         //délai de 1seconde pour laisser le temps aux 2 capteurs de prendre leurs mesures et pour aider la lecture
}
