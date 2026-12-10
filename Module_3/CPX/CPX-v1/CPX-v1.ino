/*
 * CPX synchronisé avec ESP32 (Option B : 4 fils de commande)
 * Même code à téléverser sur les 4 Circuit Playground Express.
 *
 * Branchement par CPX :
 *   - A3  (sortie) -> entrée ESP32 (GPIO 35, 34, 36 ou 39) + résistance 10 kOhm vers GND
 *   - A2  (entrée) <- sortie ESP32 (GPIO 4, 21, 22 ou 23)
 *   - GND          -> GND commun
 *   - micro-USB    -> alimentation 5 V
 */

#include <Adafruit_CircuitPlayground.h>
#include <math.h>

const int SIGNAL_PIN = A3; // Vers ESP32 : impulsion HIGH quand mouvement détecté
const int SYNC_PIN   = A2; // Depuis ESP32 : HIGH = éteindre, LOW = allumer mauve

const float SEUIL_MOUVEMENT = 3.5;         // m/s^2 d'écart par rapport à la gravité
const int LUMINOSITE_MAX    = 80;          // 0 à 255
const unsigned long DUREE_IMPULSION = 300; // ms d'impulsion vers l'ESP32
const unsigned long INTERVALLE_FONDU = 25; // ms par pas de fondu
const int PAS_EXTINCTION = 3;              // extinction rapide et douce (~650 ms)
const int PAS_ALLUMAGE   = 1;              // rallumage lent et organique (~2 s)

int luminositeActuelle = 0; // Démarre éteint et s'allume graduellement au démarrage
unsigned long dernierPasFondu = 0;
unsigned long finImpulsion = 0;
bool impulsionActive = false;

void appliquerMauve(int lum) {
  if (lum <= 0) {
    CircuitPlayground.clearPixels();
    return;
  }
  CircuitPlayground.setBrightness(lum);
  for (int i = 0; i < 10; i++) {
    CircuitPlayground.setPixelColor(i, 160, 0, 255);
  }
}

void setup() {
  Serial.begin(115200);
  CircuitPlayground.begin();

  pinMode(SIGNAL_PIN, OUTPUT);
  digitalWrite(SIGNAL_PIN, LOW);

  pinMode(SYNC_PIN, INPUT_PULLDOWN); // LOW par défaut si A2 n'est pas encore branché

  appliquerMauve(0);
}

void loop() {
  unsigned long maintenant = millis();
  bool ordreEteindre = (digitalRead(SYNC_PIN) == HIGH);

  // 1. Gestion non bloquante du fondu lumineux selon A2
  int cible = ordreEteindre ? 0 : LUMINOSITE_MAX;
  if (luminositeActuelle != cible && (maintenant - dernierPasFondu >= INTERVALLE_FONDU)) {
    dernierPasFondu = maintenant;
    if (luminositeActuelle < cible) {
      luminositeActuelle = min(cible, luminositeActuelle + PAS_ALLUMAGE);
    } else {
      luminositeActuelle = max(cible, luminositeActuelle - PAS_EXTINCTION);
    }
    appliquerMauve(luminositeActuelle);
  }

  // 2. Fin de l'impulsion vers l'ESP32
  if (impulsionActive && maintenant >= finImpulsion) {
    digitalWrite(SIGNAL_PIN, LOW);
    impulsionActive = false;
  }

  // 3. Détection de mouvement uniquement au repos (écosystème allumé)
  if (!ordreEteindre && !impulsionActive) {
    float x = CircuitPlayground.motionX();
    float y = CircuitPlayground.motionY();
    float z = CircuitPlayground.motionZ();
    float accelTotale = sqrt(x * x + y * y + z * z);
    float ecart = fabs(accelTotale - 9.81);

    if (ecart > SEUIL_MOUVEMENT) {
      Serial.print("Mouvement detecte, ecart : ");
      Serial.println(ecart);
      digitalWrite(SIGNAL_PIN, HIGH);
      impulsionActive = true;
      finImpulsion = maintenant + DUREE_IMPULSION;
    }
  }

  delay(10);
}
