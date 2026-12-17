/*
 * Créatures pneumatiques ESP32 + Circuit Playground Express (Option B)
 *
 * Scénario immersif :
 *   - État "vie" : respiration continue (gonfle 6 s -> stabilise 0,5 s -> dégonfle 6 s -> stabilise 0,5 s),
 *     Les 2 pompes ASPIRENT ensemble pendant le dégonflage. Pendant le gonflage, les pompes ne font rien.
 *     CPX allumés en mauve. L'ESP32 écoute les CPX en permanence pendant la respiration.
 *   - Perturbation (un CPX bouge) : le CPX touché s'éteint tout de suite, les autres suivent
 *     immédiatement un par un (ordre aléatoire) pendant un court dégonflage, puis tout s'arrête.
 *   - Pause globale : tout reste éteint et figé pendant 15 s.
 *   - Retour à la vie : les CPX se rallument EN MÊME TEMPS que le gonflage (6 s, pompes à l'arrêt),
 *     puis stabilisation (0,5 s) et reprise du cycle de respiration.
 *
 * GPIO Pompes / Valve / LED témoin
 *   Pompe aspirer 1  IN1/IN2 : 27 / 14
 *   Pompe aspirer 2  IN1/IN2 : 25 / 26   (ex-pompe à gonfler : brancher son tuyau sur l'ENTRÉE d'air de la pompe)
 *   Valve            IN1/IN2 : 32 / 33   (rouge AOUT1, noir AOUT2)
 *   LED témoin               : 13        (220 Ω)
 *
 * GPIO CPX (entrées A3 avec résistance pull-down 10 kΩ vers GND)
 *   CPX 1 A3 -> GPIO 35    |    CPX 1 A2 <- GPIO 4
 *   CPX 2 A3 -> GPIO 34    |    CPX 2 A2 <- GPIO 21
 *   CPX 3 A3 -> GPIO 18    |    CPX 3 A2 <- GPIO 22
 *   CPX 4 A3 -> GPIO 19    |    CPX 4 A2 <- GPIO 23
 */

const int POMPE_ASPIRE_2_IN1 = 25;
const int POMPE_ASPIRE_2_IN2 = 26;
const int POMPE_ASPIRE_1_IN1 = 27;
const int POMPE_ASPIRE_1_IN2 = 14;
const int VALVE_IN1           = 32;
const int VALVE_IN2           = 33;
const int LED_PIN             = 13;

// Nombre de CPX branchés (mettre 2 pour tes tests, puis 4 pour l'installation finale)
const int NB_CPX = 4;
const int CPX_IN[4]  = {35, 34, 18, 19}; // Depuis A3 de chaque CPX (10 kΩ vers GND)
const int CPX_OUT[4] = {4, 21, 22, 23};  // Vers A2 de chaque CPX (HIGH = éteint, LOW = mauve)

// Timings du scénario (en ms)
const unsigned long DUREE_RESPIRATION   = 6000;  // 6 s gonflage / 6 s dégonflage
const unsigned long DUREE_STABILISATION = 500;  // 0.5 s de pause entre chaque phase
const unsigned long DUREE_DEGONFLAGE_PERTURBATION = 2500; // court dégonflage au toucher
const unsigned long DELAI_CASCADE_MIN   = 350;   // délai min entre chaque CPX qui s'éteint
const unsigned long DELAI_CASCADE_MAX   = 750;   // délai max entre chaque CPX qui s'éteint
const unsigned long DUREE_PAUSE_GLOBALE = 15000; // 15 s tout éteint et immobile

// États de la respiration
enum PhaseVie {
  PHASE_DEGONFLER,
  PHASE_PAUSE_BAS,
  PHASE_GONFLER,
  PHASE_PAUSE_HAUT
};

PhaseVie phaseActuelle = PHASE_DEGONFLER;
unsigned long debutPhase = 0;

void setup() {
  Serial.begin(115200);
  randomSeed(esp_random());

  pinMode(POMPE_ASPIRE_2_IN1, OUTPUT);
  pinMode(POMPE_ASPIRE_2_IN2, OUTPUT);
  pinMode(POMPE_ASPIRE_1_IN1, OUTPUT);
  pinMode(POMPE_ASPIRE_1_IN2, OUTPUT);
  pinMode(VALVE_IN1, OUTPUT);
  pinMode(VALVE_IN2, OUTPUT);
  pinMode(LED_PIN, OUTPUT);

  for (int i = 0; i < 4; i++) {
    pinMode(CPX_IN[i], INPUT);
    pinMode(CPX_OUT[i], OUTPUT);
    digitalWrite(CPX_OUT[i], HIGH); // Éteint au tout début
  }

  toutArret();

  // Éveil initial : gonfle 6 s pendant que la lumière mauve s'allume graduellement
  Serial.println("Demarrage : eveil de l'ecosysteme (gonflage 6 s + lumiere)");
  eveilAvecGonflage();

  // Démarre la boucle de respiration par le dégonflage
  demarrerPhase(PHASE_DEGONFLER);
  Serial.println("Ecosysteme en vie : respiration active");
}

void loop() {
  // 1. Écoute permanente des CPX pendant la respiration
  int cpxTouche = detecterCpx();
  if (cpxTouche != -1) {
    gererPerturbation(cpxTouche);
    demarrerPhase(PHASE_DEGONFLER);
    return;
  }

  // 2. Avancement de la respiration (6 s -> 2 s -> 6 s -> 2 s)
  unsigned long ecoule = millis() - debutPhase;
  switch (phaseActuelle) {
    case PHASE_DEGONFLER:
      if (ecoule >= DUREE_RESPIRATION) {
        demarrerPhase(PHASE_PAUSE_BAS);
      }
      break;

    case PHASE_PAUSE_BAS:
      if (ecoule >= DUREE_STABILISATION) {
        demarrerPhase(PHASE_GONFLER);
      }
      break;

    case PHASE_GONFLER:
      if (ecoule >= DUREE_RESPIRATION) {
        demarrerPhase(PHASE_PAUSE_HAUT);
      }
      break;

    case PHASE_PAUSE_HAUT:
      if (ecoule >= DUREE_STABILISATION) {
        demarrerPhase(PHASE_DEGONFLER);
      }
      break;
  }

  delay(20);
}

void demarrerPhase(PhaseVie nouvellePhase) {
  phaseActuelle = nouvellePhase;
  debutPhase = millis();

  switch (phaseActuelle) {
    case PHASE_GONFLER:
      Serial.println("Vie : GONFLER (6 s, pompes a l'arret)");
      arreterPompes();
      activerValve();
      digitalWrite(LED_PIN, HIGH);
      break;

    case PHASE_PAUSE_HAUT:
      Serial.println("Vie : STABILISER haut (0.5 s)");
      arreterPompes(); // la valve reste activée pour tenir la pression
      digitalWrite(LED_PIN, HIGH);
      break;

    case PHASE_DEGONFLER:
      Serial.println("Vie : DEGONFLER (6 s, 2 pompes aspirent)");
      arreterPompes();
      desactiverValve();
      delay(80);
      aspirerAvecDeuxPompes();
      digitalWrite(LED_PIN, HIGH);
      break;

    case PHASE_PAUSE_BAS:
      Serial.println("Vie : STABILISER bas (0.5 s)");
      arreterPompes();
      desactiverValve();
      digitalWrite(LED_PIN, HIGH);
      break;
  }
}

void gererPerturbation(int cpxTouche) {
  Serial.print("Perturbation sur CPX ");
  Serial.println(cpxTouche + 1);

  // 1. Le CPX touché s'éteint tout de suite
  digitalWrite(CPX_OUT[cpxTouche], HIGH);

  // 2. Prépare l'ordre aléatoire des autres CPX
  int autres[4];
  int nbAutres = 0;
  for (int i = 0; i < NB_CPX; i++) {
    if (i != cpxTouche) {
      autres[nbAutres++] = i;
    }
  }
  for (int i = nbAutres - 1; i > 0; i--) {
    int j = random(0, i + 1);
    int tmp = autres[i];
    autres[i] = autres[j];
    autres[j] = tmp;
  }

  // 3. Démarre le court dégonflage et enchaîne l'extinction des autres CPX tout de suite
  Serial.println("Degonflage perturbation + extinction en cascade");
  arreterPompes();
  desactiverValve();
  delay(80);
  aspirerAvecDeuxPompes();

  unsigned long debutDegonflage = millis();
  unsigned long prochainCpxTemps = debutDegonflage + random(DELAI_CASCADE_MIN, DELAI_CASCADE_MAX + 1);
  int indexCascade = 0;

  while (millis() - debutDegonflage < DUREE_DEGONFLAGE_PERTURBATION || indexCascade < nbAutres) {
    unsigned long maintenant = millis();

    // Éteint les autres CPX un par un tout de suite
    if (indexCascade < nbAutres && maintenant >= prochainCpxTemps) {
      Serial.print("Extinction CPX ");
      Serial.println(autres[indexCascade] + 1);
      digitalWrite(CPX_OUT[autres[indexCascade]], HIGH);
      indexCascade++;
      prochainCpxTemps = maintenant + random(DELAI_CASCADE_MIN, DELAI_CASCADE_MAX + 1);
    }

    // Coupe la pompe dès la fin du court dégonflage
    if (maintenant - debutDegonflage >= DUREE_DEGONFLAGE_PERTURBATION) {
      arreterPompes();
    }

    digitalWrite(LED_PIN, ((maintenant / 150) % 2) == 0 ? HIGH : LOW);
    delay(20);
  }

  arreterPompes();
  desactiverValve();

  // 4. Pause globale de 15 s (tout est figé et éteint)
  Serial.println("PAUSE globale 15 s (ecosysteme fige)");
  attendreEnClignotant(DUREE_PAUSE_GLOBALE, 500);

  // 5. Retour à la vie : gonfle 6 s et rallume les CPX en même temps graduellement
  Serial.println("Retour a la vie : gonflage 6 s + rallumage graduel");
  eveilAvecGonflage();
}

void eveilAvecGonflage() {
  // Allume tous les CPX (fondu progressif géré par chaque CPX) en même temps que le gonflage
  for (int i = 0; i < NB_CPX; i++) {
    digitalWrite(CPX_OUT[i], LOW);
  }

  // Les pompes ne font rien pendant le gonflage
  arreterPompes();
  activerValve();
  attendreEnClignotant(DUREE_RESPIRATION, 150);

  // Stabilisation 0,5 s avant de réarmer la détection
  arreterPompes();
  Serial.println("Stabilisation 0.5 s avant reprise");
  attendreEnClignotant(DUREE_STABILISATION, 300);
  digitalWrite(LED_PIN, HIGH);
}

int detecterCpx() {
  for (int i = 0; i < NB_CPX; i++) {
    if (digitalRead(CPX_IN[i]) == HIGH) {
      return i;
    }
  }
  return -1;
}

void attendreEnClignotant(unsigned long duree, unsigned long periode) {
  unsigned long debut = millis();
  while (millis() - debut < duree) {
    digitalWrite(LED_PIN, ((millis() / periode) % 2) == 0 ? HIGH : LOW);
    delay(20);
  }
  digitalWrite(LED_PIN, LOW);
}

void activerValve() {
  digitalWrite(VALVE_IN1, HIGH);
  digitalWrite(VALVE_IN2, LOW);
}

void desactiverValve() {
  digitalWrite(VALVE_IN1, LOW);
  digitalWrite(VALVE_IN2, LOW);
}

void aspirerAvecDeuxPompes() {
  digitalWrite(POMPE_ASPIRE_1_IN1, HIGH);
  digitalWrite(POMPE_ASPIRE_1_IN2, LOW);
  digitalWrite(POMPE_ASPIRE_2_IN1, HIGH);
  digitalWrite(POMPE_ASPIRE_2_IN2, LOW);
}

void arreterPompes() {
  digitalWrite(POMPE_ASPIRE_2_IN1, LOW);
  digitalWrite(POMPE_ASPIRE_2_IN2, LOW);
  digitalWrite(POMPE_ASPIRE_1_IN1, LOW);
  digitalWrite(POMPE_ASPIRE_1_IN2, LOW);
}

void toutArret() {
  arreterPompes();
  desactiverValve();
  digitalWrite(LED_PIN, LOW);
}
