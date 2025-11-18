#include <Arduino.h>  // bibliothèque d'Arduino avec les fonctions et définitions de base pour utiliser un Arduino.
#include <MicroOscSlip.h>  //permet de gérer la communication OSC (Open Sound Control).//permet de créer des effets lumineux.
#include <M5_PbHub.h>
#include <FastLED.h>
 
MicroOscSlip<128> monOsc(& Serial);  //Création d'un objet monOsc qui utilise la bibliothèque
//Le <128> spécifie la taille du tampon pour l'OSC (c'est la quantité de données qu'il peut gérer).
 
 
#define CANAL_KEY_UNIT_BOUTON 1  
 
M5_PbHub myPbHub;
unsigned long monChronoDepart ;
 
void setup() {
 
  Serial.begin(115200);
 
    //initialiser pour la communication idec
    Wire.begin();
    myPbHub.begin();
 
    myPbHub.setPixelCount( CANAL_KEY_UNIT_BOUTON , 1);
 
}
 
// FONCTION QUI SERA APPELÉE LORSQU'UN N'IMPORTTE QUEL MESSAGE OSC EST REÇU
// receivedOscMessage est le message reçu
void myOscMessageParser(MicroOscMessage & receivedOscMessage) {
  // Ici, un if et receivedOscMessage.checkOscAddress() est utilisé pour traiter les différents messages
  if (receivedOscMessage.checkOscAddress("/pixel")) {  // MODIFIER /pixel pour l'adresse qui sera reçue
       int premierArgument = receivedOscMessage.nextAsInt(); // Récupérer le premier argument du message en tant que int
       int deuxiemerArgument = receivedOscMessage.nextAsInt(); // SI NÉCESSAIRE, récupérer un autre int
       int troisiemerArgument = receivedOscMessage.nextAsInt(); // SI NÉCESSAIRE, récupérer un autre int
       myPbHub.setPixelColor( CANAL_KEY_UNIT_BOUTON , 0 , premierArgument,deuxiemerArgument,troisiemerArgument );
       // UTILISER ici les arguments récupérés
 
   // SI NÉCESSAIRE, ajouter d'autres if pour recevoir des messages avec d'autres adresses
   } else if (receivedOscMessage.checkOscAddress("/autre")) {  // MODIFIER /autre une autre adresse qui sera reçue
       // ...
   }
}
 
void loop() {
  monOsc.onOscMessageReceived(myOscMessageParser);
 
  if ( millis() - monChronoDepart >= 20 ) {
    monChronoDepart = millis();
    int maLectureKey = myPbHub.digitalRead( CANAL_KEY_UNIT_BOUTON );
    monOsc.sendInt("/bouton", maLectureKey);
    // // ... METTRE ici le code à ralentir
    // comme l'envoi des messages OSC
 
  }
  //Ça affiche une valeur et passe à la ligne suivante.
  //Serial.println(maLectureBouton);
 
  delay(100);
 
 
}