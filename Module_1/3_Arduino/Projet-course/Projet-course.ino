#include <Adafruit_CircuitPlayground.h>

int duree = 30;              // secondes
unsigned long debut = 0;     // moment où le timer a démarré

void setup() {
  CircuitPlayground.begin();
  CircuitPlayground.setBrightness(40);
  debut = millis();          // démarre le chrono
}

void loop() {
  // Reset avec un des deux boutons
  if (CircuitPlayground.leftButton() || CircuitPlayground.rightButton()) {
    CircuitPlayground.playTone(880, 80);
    debut = millis();
    delay(200);              // évite de reset 100 fois d'un coup
    return;
  }

  // Combien de secondes se sont écoulées ?
  int passe = (millis() - debut) / 1000;

  // Timer terminé ?
  if (passe >= duree) {
    // Clignote rouge + son, puis recommence
    for (int i = 0; i < 10; i++) CircuitPlayground.setPixelColor(i, 255, 0, 0);
    CircuitPlayground.playTone(400, 200);
    delay(200);
    CircuitPlayground.clearPixels();
    delay(200);

    // après quelques clignotements, on peut laisser boucler
    // ou forcer un restart ici :
    if (passe >= duree + 3) {   // ~3 secondes d'alarme
      debut = millis();
    }
    return;
  }

  // Temps restant en secondes
  int reste = duree - passe;

  // Combien de LED allumer ? (1 à 10)
  // Exemple : duree=30, reste=30 → 10 LED
  //           reste=3  → 1 LED
  int nbLed = (reste * 10) / duree;
  if (nbLed < 1) nbLed = 1;

  // Afficher le cercle vert
  for (int i = 0; i < 10; i++) {
    if (i < nbLed) {
      CircuitPlayground.setPixelColor(i, 0, 255, 0);
    } else {
      CircuitPlayground.setPixelColor(i, 0, 0, 0);
    }
  }
}