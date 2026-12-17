int pirPin = 35;
int ledPin = 13;
int pirState = 0;

void setup() {
  pinMode(pirPin, INPUT);
  pinMode(ledPin, OUTPUT);
  Serial.begin(115200);

  Serial.println("Capteur en chauffe, ne bouge pas...");
  delay(45000); // 45 secondes, ajuste selon ton capteur
  Serial.println("Capteur pret");
}

void loop() {
  pirState = digitalRead(pirPin);

  if (pirState == HIGH) {
    digitalWrite(ledPin, HIGH);
    Serial.println("Motion detected");
  } else {
    digitalWrite(ledPin, LOW);
    Serial.println("No motion");
  }

  delay(500);
}