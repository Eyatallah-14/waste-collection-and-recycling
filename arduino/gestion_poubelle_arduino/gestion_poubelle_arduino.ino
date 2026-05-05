// ============================================================
//  PROJET  : Gestion Poubelle Intelligente
//  VERSION : Finale (LCD I2C + Buzzer actif + HC-SR04)
//  CARTE   : Arduino UNO sur COM7
//
//  BRANCHEMENTS :
//    HC-SR04  : VCC->5V  GND->GND  TRIG->D9  ECHO->D10
//    LCD I2C  : VCC->5V  GND->GND  SDA->A4   SCL->A5
//    Buzzer   : (+)->D8  (-)->GND
//
//  LIBRAIRIE REQUISE : LiquidCrystal I2C by Frank de Brabander
// ============================================================

#include <Wire.h>
#include <LiquidCrystal_I2C.h>

// ---- Pins ----
#define TRIG_PIN        9
#define ECHO_PIN        10
#define BUZZER_PIN      8

// ---- Seuils (en cm) ----
#define SEUIL_PLEINE    10    // < 10cm  -> PLEINE
#define SEUIL_ATTENTION 20    // < 20cm  -> ATTENTION
#define PROFONDEUR_VIDE 40    // cm quand poubelle completement vide

// ---- LCD I2C ----
// Si rien ne s affiche, change 0x3F par 0x27
LiquidCrystal_I2C lcd(0x3F, 16, 2);

// ---- Variables globales ----
int  distanceCm     = 0;
bool estPleine      = false;
bool estAttention   = false;
unsigned long dernierEnvoi = 0;
bool dernierEtatPleine = false;  // pour eviter les alertes repetees

// ============================================================
//  SETUP
// ============================================================
void setup() {
  pinMode(TRIG_PIN, OUTPUT);
  pinMode(ECHO_PIN, INPUT);
  pinMode(BUZZER_PIN, OUTPUT);
  digitalWrite(BUZZER_PIN, LOW);  // silence au demarrage

  Serial.begin(9600);

  lcd.init();
  lcd.backlight();
  lcd.clear();
  lcd.setCursor(0, 0); lcd.print("  POUBELLE IQ   ");
  lcd.setCursor(0, 1); lcd.print("  Demarrage...  ");
  delay(2000);
  lcd.clear();

  Serial.println("SYSTEME:PRET");
}

// ============================================================
//  LOOP
// ============================================================
void loop() {
  distanceCm = lireDistance();

  // Calcul etat
  if (distanceCm > 0 && distanceCm <= SEUIL_PLEINE) {
    estPleine   = true;
    estAttention = false;
  } else if (distanceCm > SEUIL_PLEINE && distanceCm <= SEUIL_ATTENTION) {
    estPleine   = false;
    estAttention = true;
  } else {
    estPleine   = false;
    estAttention = false;
  }

  afficherLCD();
  activerBuzzer();
  envoyerDonneesQt();

  delay(600);
}

// ============================================================
//  CAPTEUR HC-SR04
// ============================================================
int lireDistance() {
  digitalWrite(TRIG_PIN, LOW);
  delayMicroseconds(2);
  digitalWrite(TRIG_PIN, HIGH);
  delayMicroseconds(10);
  digitalWrite(TRIG_PIN, LOW);
  long duree = pulseIn(ECHO_PIN, HIGH, 30000);
  if (duree == 0) return -1;
  int d = (int)(duree * 0.0343 / 2);
  return (d > 400) ? -1 : d;
}

int calculerTaux(int distance) {
  if (distance < 0) return 0;
  int t = map(distance, PROFONDEUR_VIDE, 2, 0, 100);
  return constrain(t, 0, 100);
}

// ============================================================
//  LCD I2C
// ============================================================
void afficherLCD() {
  lcd.clear();
  int taux = calculerTaux(distanceCm);

  if (distanceCm < 0) {
    lcd.setCursor(0, 0); lcd.print("Capteur ERROR   ");
    lcd.setCursor(0, 1); lcd.print("Verif D9 / D10  ");

  } else if (estPleine) {
    lcd.setCursor(0, 0); lcd.print("!! PLEINE !!    ");
    lcd.setCursor(0, 1); lcd.print("Taux: 100%      ");

  } else if (estAttention) {
    lcd.setCursor(0, 0);
    lcd.print("Attention: "); lcd.print(taux); lcd.print("%   ");
    lcd.setCursor(0, 1);
    lcd.print("Dist: "); lcd.print(distanceCm); lcd.print(" cm      ");

  } else {
    lcd.setCursor(0, 0); lcd.print("Poubelle OK     ");
    lcd.setCursor(0, 1);
    lcd.print("Taux: "); lcd.print(taux); lcd.print("%        ");
  }
}

// ============================================================
//  BUZZER (compatible actif et passif)
// ============================================================
void activerBuzzer() {
  if (estPleine) {
    // 3 bips urgence
    for (int i = 0; i < 3; i++) {
      digitalWrite(BUZZER_PIN, HIGH);
      delay(150);
      digitalWrite(BUZZER_PIN, LOW);
      delay(150);
    }
  } else if (estAttention) {
    // 1 bip avertissement
    digitalWrite(BUZZER_PIN, HIGH);
    delay(400);
    digitalWrite(BUZZER_PIN, LOW);
    delay(200);
  } else {
    // Silence force
    digitalWrite(BUZZER_PIN, LOW);
  }
}

// ============================================================
//  COMMUNICATION SERIE -> QT (via USB COM7)
//  Format lu par ArduinoSerialReader.cpp dans le projet Qt
// ============================================================
void envoyerDonneesQt() {
  unsigned long now = millis();
  if (now - dernierEnvoi < 1000) return;
  dernierEnvoi = now;

  int taux = calculerTaux(distanceCm);

  Serial.print("DISTANCE:"); Serial.println(distanceCm);
  Serial.print("TAUX:");     Serial.println(taux);

  if (estPleine)        Serial.println("STATUT:PLEINE");
  else if (estAttention) Serial.println("STATUT:ATTENTION");
  else                  Serial.println("STATUT:OK");

  Serial.println("---");
}
