// === BIBLIOTEKE ===
#include <DHT11.h>
#include <LiquidCrystal.h>
#include <Servo.h>

// === DEFINICIJE PINOVA ===
// DHT11 senzor
#define DHT_PIN 13

// LCD 16x2
#define RS 12
#define EN 11
#define D4 5
#define D5 4
#define D6 3
#define D7 2

// Servo
#define SERVO_PIN 10

// Releji
#define OVL_PIN 9
#define PELTIER_PIN 8
#define LED_PIN 7
#define VENT_PIN 6

// MQ135 senzor
#define MQ135_PIN A0
#define prag 140

// Tipkala za faze
#define FAZA1_PIN A1
#define FAZA2_PIN A2
#define FAZA3_PIN A3
#define FAZA4_PIN A4

// === GLOBALNE VARIJABLE ===
int temperatura = 0, vlaga = 0, mq = 0;
int faza = 1; // 1 = kolonizacija, 2 = inicijacija, 3 = rast, 4 = odmor

// === OBJEKTI ===
LiquidCrystal lcd(RS, EN, D4, D5, D6, D7);
DHT11 dht(DHT_PIN);
Servo servo;

// === FUNKCIJE ===

void prikaziPodatkeNaLCD() {
  lcd.begin(16, 2);
  lcd.setCursor(0, 0);
  lcd.print("T: ");
  lcd.print(temperatura);
  lcd.print((char)223);
  lcd.print("C RH: ");
  lcd.print(vlaga);
  lcd.print("% ");
  lcd.setCursor(0, 1);
  lcd.print("Faza: ");
  lcd.print(faza);
}

void ocitajDHT() {
  int t, h;
  if (!dht.readTemperatureHumidity(t, h)) {
    temperatura = t;
    vlaga = h;
  }
}

void ocitajMQ135() {
  mq = analogRead(MQ135_PIN);
  
  float napon = mq * (5.0 / 1023.0);

  Serial.print("MQ135: ");
  Serial.print(mq);
  Serial.print(" | ");
  Serial.print(napon, 2);
  Serial.print(" V");

  if (mq < prag)
    Serial.println(" | UPOZORENJE: Plin!"); 
  else
    Serial.println(" | Normalno");
}


void ocitajTipkala() {
  if (digitalRead(FAZA1_PIN) == HIGH){ 
    faza = 1;
    return;}
  if (digitalRead(FAZA2_PIN) == HIGH) {
    faza = 2;
    return;}
  if (digitalRead(FAZA3_PIN) == HIGH) {
    faza = 3;
    return;}
  if (digitalRead(FAZA4_PIN) == HIGH) {
    faza = 4;
    return;}
}

void upravljajFazom() {
  switch (faza) {
    case 1: // Kolonizacija
      digitalWrite(OVL_PIN, vlaga >= 90 ? LOW : HIGH);
      digitalWrite(PELTIER_PIN, temperatura > 24 ? HIGH : LOW);
      digitalWrite(LED_PIN, LOW);
      digitalWrite(VENT_PIN, mq < prag ? HIGH : LOW);
      servo.write(mq < prag ? 180 : 130);
      break;

    case 2: // Inicijacija plodova
      digitalWrite(OVL_PIN, vlaga < 95 ? HIGH : LOW);
      digitalWrite(PELTIER_PIN, temperatura > 22 ? HIGH : LOW);
      digitalWrite(LED_PIN, (millis() / 43200000) % 2 ? LOW : HIGH);
      digitalWrite(VENT_PIN, mq < prag ? HIGH : LOW);
      servo.write(mq < prag ? 180 : 130);
      break;

    case 3: // Rast plodova
      digitalWrite(OVL_PIN, vlaga <= 85 ? HIGH : LOW);
      digitalWrite(PELTIER_PIN, temperatura > 22 ? HIGH : LOW);
      digitalWrite(LED_PIN, (millis() / 43200000) % 2 ? LOW : HIGH);
      digitalWrite(VENT_PIN, mq < prag ? HIGH : LOW);
      servo.write(mq < prag ? 180 : 130);
      break;

    case 4: // Odmor
      digitalWrite(OVL_PIN, vlaga <=  90 ? HIGH : LOW);
      digitalWrite(PELTIER_PIN, temperatura > 22 ? HIGH : LOW);
      digitalWrite(LED_PIN, LOW);
      digitalWrite(VENT_PIN, mq < prag ? HIGH : LOW);
      servo.write(mq < prag ? 180 : 130);
      break;
  }
}

// === SETUP ===
void setup() {
  Serial.begin(9600);
  servo.attach(SERVO_PIN);

  pinMode(OVL_PIN, OUTPUT);
  pinMode(PELTIER_PIN, OUTPUT);
  pinMode(LED_PIN, OUTPUT);
  pinMode(VENT_PIN, OUTPUT);

  pinMode(FAZA1_PIN, INPUT);
  pinMode(FAZA2_PIN, INPUT);
  pinMode(FAZA3_PIN, INPUT);
  pinMode(FAZA4_PIN, INPUT);
}

// === LOOP ===
void loop() {
  ocitajTipkala();
  ocitajDHT();
  ocitajMQ135();
  upravljajFazom();
  prikaziPodatkeNaLCD();
  delay(500);
}
