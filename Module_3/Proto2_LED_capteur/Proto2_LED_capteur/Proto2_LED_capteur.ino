const int POMPE_GONFLER_IN1   = 25;
const int POMPE_GONFLER_IN2   = 26;
const int POMPE_DEGONFLER_IN1 = 27;
const int POMPE_DEGONFLER_IN2 = 14;
const int VALVE_IN1           = 32;
const int VALVE_IN2           = 33;
const int MOTION_PIN          = 35;

int dureeGonflage   = 5000;
int dureeMaintien   = 3000;
int dureeDegonflage = 3500;
int dureePause      = 1000;

const unsigned long TEMPS_CHAUFFE = 45000; // 45 s, à ajuster selon ton capteur

bool dernierEtatMouvement = false;

void setup() {
  Serial.begin(115200);

  pinMode(POMPE_GONFLER_IN1, OUTPUT);
  pinMode(POMPE_GONFLER_IN2, OUTPUT);
  pinMode(POMPE_DEGONFLER_IN1, OUTPUT);
  pinMode(POMPE_DEGONFLER_IN2, OUTPUT);
  pinMode(VALVE_IN1, OUTPUT);
  pinMode(VALVE_IN2, OUTPUT);
  pinMode(MOTION_PIN, INPUT);

  toutArret();

  Serial.println("Capteur en chauffe, ne bouge pas...");
  delay(TEMPS_CHAUFFE);
  dernierEtatMouvement = digitalRead(MOTION_PIN);

  Serial.println("Systeme pneumatique pret");
}

void loop() {
  bool etatMouvement = digitalRead(MOTION_PIN);

  // Déclenche seulement sur le front LOW -> HIGH
  if (etatMouvement == HIGH && dernierEtatMouvement == LOW) {
    activerSysteme();
  }

  dernierEtatMouvement = etatMouvement;
}

void activerSysteme() {
  Serial.println("Mouvement detecte, systeme active");
  gonfler();
  tenir();
  degonfler();
  attendre();
}

void activerValve() {
  digitalWrite(VALVE_IN1, HIGH);
  digitalWrite(VALVE_IN2, LOW);
}

void desactiverValve() {
  digitalWrite(VALVE_IN1, LOW);
  digitalWrite(VALVE_IN2, LOW);
}

void activerPompeGonfler() {
  digitalWrite(POMPE_DEGONFLER_IN1, LOW);
  digitalWrite(POMPE_DEGONFLER_IN2, LOW);
  digitalWrite(POMPE_GONFLER_IN1, HIGH);
  digitalWrite(POMPE_GONFLER_IN2, LOW);
}

void activerPompeDegonfler() {
  digitalWrite(POMPE_GONFLER_IN1, LOW);
  digitalWrite(POMPE_GONFLER_IN2, LOW);
  digitalWrite(POMPE_DEGONFLER_IN1, HIGH);
  digitalWrite(POMPE_DEGONFLER_IN2, LOW);
}

void arreterPompes() {
  digitalWrite(POMPE_GONFLER_IN1, LOW);
  digitalWrite(POMPE_GONFLER_IN2, LOW);
  digitalWrite(POMPE_DEGONFLER_IN1, LOW);
  digitalWrite(POMPE_DEGONFLER_IN2, LOW);
}

void toutArret() {
  arreterPompes();
  desactiverValve();
}

void gonfler() {
  Serial.println("GONFLER : pompe gonfler seule");
  arreterPompes();
  activerValve();
  delay(100);
  activerPompeGonfler();
  delay(dureeGonflage);
  arreterPompes();
}

void tenir() {
  Serial.println("TENIR : les deux pompes arretees");
  arreterPompes();
  activerValve();
  delay(dureeMaintien);
}

void degonfler() {
  Serial.println("DEGONFLER : pompe degonfler seule");
  arreterPompes();
  desactiverValve();
  delay(100);
  activerPompeDegonfler();
  delay(dureeDegonflage);
  arreterPompes();
}

void attendre() {
  Serial.println("ATTENDRE");
  toutArret();
  delay(dureePause);
}
