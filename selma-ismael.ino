
#include <DHT.h>
int capteur = A0;
int lumiere; 
DHT dht(2, DHT11);
void setup() {
  // put your setup code here, to run once:
Serial.begin(9600);
dht.begin();
}

void loop() {
  // put your main code here, to run repeatedly:
  float T= dht.readTemperature();
  float H= dht.readHumidity();
lumiere= analogRead(capteur);
Serial.print("lum= ");
Serial.println(lumiere);
Serial.print("temp= ");
Serial.println(T);
Serial.print("hum= ");
Serial.println(H);
delay(1000);
}
