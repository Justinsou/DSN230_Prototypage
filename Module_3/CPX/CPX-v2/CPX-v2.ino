/*
 * CPX synchronisé avec ESP32 (v3-sync : respiration calée sur les pompes)
 * Même code à téléverser sur les 4 Circuit Playground Express.
 *
 * Cycle de lumière (13 s), calé sur le cycle des pompes de l'ESP32 :
 *   gonfle 6 s     -> la lumière monte
 *   pause  0,5 s   -> la lumière reste en haut
 *   dégonfle 6 s   -> la lumière descend
 *   pause  0,5 s   -> la lumière reste en bas
 *
 * Le début du cycle est recalé chaque fois que l'ESP32 rallume les CPX
 * (A2 passe de HIGH à LOW = début du gonflage).
 *
 * IMPORTANT : si tu changes DUREE_RESPIRATION / DUREE_STABILISATION dans le code
 * de l'ESP32, change T_RESPIRATION / T_PAUSE ici aussi, puis retéléverse.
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
const int SYNC_PIN   = A2; // Depuis ESP32 : HIGH = éteindre, LOW = allumer

const float SEUIL_MOUVEMENT = 3.5;         // m/s^2 d'écart par rapport à la gravité
const unsigned long DUREE_IMPULSION = 300; // ms d'impulsion vers l'ESP32

// --- À garder identique au code de l'ESP32 ---
const unsigned long T_RESPIRATION = 6000;  // = DUREE_RESPIRATION (gonflage ou dégonflage)
const unsigned long T_PAUSE       = 500;   // = DUREE_STABILISATION
const unsigned long T_CYCLE = 2 * (T_RESPIRATION + T_PAUSE); // 13 000 ms

// --- Intensité de la lumière ---
const float LUM_MIN = 0.15;                // en bas du cycle
const float LUM_AMPLITUDE = 0.80;          // max

// --- Fondu global (extinction / allumage commandés par l'ESP32) ---
const float VITESSE_EXTINCTION = 1.5;      // facteur/s -> extinction en ~650 ms
const float VITESSE_ALLUMAGE   = 2.0;      // facteur/s -> la lumière suit tout de suite la montée

float facteur = 0.0;                       // 0 = éteint, 1 = pleine
unsigned long dernierTemps = 0;
unsigned long debutCycle = 0;
unsigned long finImpulsion = 0;
bool impulsionActive = false;
bool ordrePrecedent = true;                // true = HIGH = éteint

// Courbe douce de 0 à 1
float douceur(float u) {
  return 0.5 - 0.5 * cos(PI * u);
}

// Niveau 0..1 selon la position dans le cycle de 13 s
float niveauCycle(unsigned long tc) {
  if (tc < T_RESPIRATION) {                          // gonflage : monte
    return douceur((float)tc / T_RESPIRATION);
  }
  tc -= T_RESPIRATION;
  if (tc < T_PAUSE) {                                // pause en haut
    return 1.0;
  }
  tc -= T_PAUSE;
  if (tc < T_RESPIRATION) {                          // dégonflage : descend
    return 1.0 - douceur((float)tc / T_RESPIRATION);
  }
  return 0.0;                                        // pause en bas
}

void afficher(unsigned long maintenant, float facteurGlobal) {
  if (facteurGlobal <= 0.0) {
    CircuitPlayground.clearPixels();
    return;
  }

  unsigned long tc = (maintenant - debutCycle) % T_CYCLE;
  float niveau = niveauCycle(tc);
  niveau = pow(niveau, 2.2);                         // correction perceptuelle
  float lum = (LUM_MIN + LUM_AMPLITUDE * niveau) * facteurGlobal;

  uint8_t v = (uint8_t)(255 * lum);
  for (int i = 0; i < 10; i++) {
    CircuitPlayground.setPixelColor(i, v, v, v);
  }
}

void setup() {
  Serial.begin(115200);
  CircuitPlayground.begin();
  CircuitPlayground.setBrightness(255);

  pinMode(SIGNAL_PIN, OUTPUT);
  digitalWrite(SIGNAL_PIN, LOW);

  pinMode(SYNC_PIN, INPUT_PULLDOWN); // LOW par défaut si A2 n'est pas encore branché

  CircuitPlayground.clearPixels();
  dernierTemps = millis();
  debutCycle = millis();
}

void loop() {
  unsigned long maintenant = millis();
  float dt = (maintenant - dernierTemps) / 1000.0;
  dernierTemps = maintenant;

  bool ordreEteindre = (digitalRead(SYNC_PIN) == HIGH);

  // 1. Recalage du cycle : A2 passe de HIGH à LOW = début du gonflage
  if (ordrePrecedent && !ordreEteindre) {
    debutCycle = maintenant;
    Serial.println("Cycle recale (debut du gonflage)");
  }
  ordrePrecedent = ordreEteindre;

  // 2. Fondu global selon A2 (non bloquant)
  if (ordreEteindre) {
    facteur = max(0.0f, facteur - VITESSE_EXTINCTION * dt);
  } else {
    facteur = min(1.0f, facteur + VITESSE_ALLUMAGE * dt);
  }
  afficher(maintenant, facteur);

  // 3. Fin de l'impulsion vers l'ESP32
  if (impulsionActive && maintenant >= finImpulsion) {
    digitalWrite(SIGNAL_PIN, LOW);
    impulsionActive = false;
  }

  // 4. Détection de mouvement uniquement au repos (écosystème allumé)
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