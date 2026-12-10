/*
  ESP32 + 2x DRV8833 + 2 pompes + valve 3 voies

  Carte 1, VM = 5 V, SLP = 3,3 V
    GPIO25 AIN1, GPIO26 AIN2 : pompe gonfler
    GPIO27 BIN1, GPIO14 BIN2 : pompe dégonfler

  Carte 2, VM = 5 V, SLP = 3,3 V
    GPIO32 AIN1, GPIO33 AIN2 : valve (rouge sur AOUT1, noir sur AOUT2)

  Tubes
    embout qui souffle  -> port plastique
    port du milieu      -> chambre
    port métal          -> embout qui aspire
*/

const int POMPE_GONFLER_IN1   = 25;
const int POMPE_GONFLER_IN2   = 26;
const int POMPE_DEGONFLER_IN1 = 27;
const int POMPE_DEGONFLER_IN2 = 14;
const int VALVE_IN1           = 32;
const int VALVE_IN2           = 33;

int dureeGonflage   = 5000;
int dureeMaintien   = 3000;
int dureeDegonflage = 3500;
int dureePause      = 1000;

void setup() {
  Serial.begin(115200);

  pinMode(POMPE_GONFLER_IN1, OUTPUT);
  pinMode(POMPE_GONFLER_IN2, OUTPUT);
  pinMode(POMPE_DEGONFLER_IN1, OUTPUT);
  pinMode(POMPE_DEGONFLER_IN2, OUTPUT);
  pinMode(VALVE_IN1, OUTPUT);
  pinMode(VALVE_IN2, OUTPUT);

  toutArret();
  Serial.println("Systeme pneumatique pret");
  delay(1000);
}

void loop() {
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
