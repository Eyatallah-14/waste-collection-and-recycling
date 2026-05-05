// ============================================================
//  Arduino Parking System (RFID + LCD + Servo + Buzzer)
//
//  Source of truth for occupancy: database (Qt side).
//  Arduino receives COUNT:N from Qt to refresh LCD.
//
//  Flow on accepted RFID:
//   1) Serial sends RFID:UID to Qt
//   2) Gate opens with buzzer (0 -> 90)
//   3) Gate closes with buzzer (90 -> 0)
//   4) Qt syncs COUNT:N back to Arduino
// ============================================================

#include <SPI.h>
#include <MFRC522.h>
#include <Wire.h>
#include <LiquidCrystal_I2C.h>
#include <Servo.h>

// ── Pins ────────────────────────────────────────────────────
#define SS_PIN       10
#define RST_PIN      9
#define BUZZER_PIN   8
#define SERVO_PIN    6

// ── Constants ───────────────────────────────────────────────
const int MAX_SPOTS = 3;

const int SERVO_CLOSED_ANGLE = 0;
const int SERVO_OPEN_ANGLE   = 90;

// ── Devices ─────────────────────────────────────────────────
MFRC522 rfid(SS_PIN, RST_PIN);
LiquidCrystal_I2C lcd(0x27, 16, 2);
Servo gateServo;

// ── State ───────────────────────────────────────────────────
int currentCount = 0;

// ── Helpers ─────────────────────────────────────────────────
void updateDisplay();
void showFullDisplay();
void warningBeepsFull();
String readUidUpper();
void moveServoWithBuzzer(int fromAngle, int toAngle);
void runBarrierCycle(const String &uid);

void setup() {
  Serial.begin(9600);

  pinMode(BUZZER_PIN, OUTPUT);
  digitalWrite(BUZZER_PIN, LOW);

  gateServo.attach(SERVO_PIN);
  gateServo.write(SERVO_CLOSED_ANGLE);

  SPI.begin();
  delay(100);
  rfid.PCD_Init();
  delay(100);

  lcd.init();
  lcd.backlight();

  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print("Bienvenue");
  lcd.setCursor(0, 1);
  lcd.print("Au parking");
  delay(1200);

  updateDisplay();
  Serial.println("READY");
}

void loop() {
  // === Scenario: Sens Output (Qt -> Arduino) ===
  // Sync command from Qt: WELCOME / COUNT:N
  if (Serial.available() > 0) {
    String cmd = Serial.readStringUntil('\n');
    cmd.trim();
    if (cmd == "WELCOME") {
      lcd.clear();
      lcd.setCursor(0, 0);
      lcd.print("Bienvenue");
      lcd.setCursor(0, 1);
      lcd.print("Au parking");
      delay(1200);
      updateDisplay();
      return;
    }
    if (cmd.startsWith("COUNT:")) {
      currentCount = cmd.substring(6).toInt();
      if (currentCount < 0) currentCount = 0;
      if (currentCount > MAX_SPOTS) currentCount = MAX_SPOTS;
      updateDisplay();
    }
  }

  // === Scenario: Sens Input (Arduino -> Qt) ===
  // Wait for new RFID and send UID to Qt
  if (!rfid.PICC_IsNewCardPresent() || !rfid.PICC_ReadCardSerial()) {
    return;
  }

  String uid = readUidUpper();
  runBarrierCycle(uid);
}

// === Scenario: Semi (LCD feedback) ===
// LCD is updated from Qt COUNT and local state only.
void updateDisplay() {
  int spotsLeft = MAX_SPOTS - currentCount;
  if (spotsLeft < 0) spotsLeft = 0;

  lcd.clear();
  if (currentCount >= MAX_SPOTS) {
    showFullDisplay();
    return;
  }

  lcd.setCursor(0, 0);
  lcd.print("Voitures:");
  lcd.print(currentCount);
  lcd.print("/");
  lcd.print(MAX_SPOTS);

  lcd.setCursor(0, 1);
  lcd.print("Libres:");
  lcd.print(spotsLeft);
}

void showFullDisplay() {
  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print("*** COMPLET ***");
  lcd.setCursor(0, 1);
  lcd.print("Places: ");
  lcd.print(MAX_SPOTS);
  lcd.print("/");
  lcd.print(MAX_SPOTS);
}

void warningBeepsFull() {
  for (int i = 0; i < 3; ++i) {
    tone(BUZZER_PIN, 1500);
    delay(120);
    noTone(BUZZER_PIN);
    delay(90);
  }
}

// === Scenario: Sens Input (Arduino -> Qt) ===
// Read RFID UID and format it for Qt.
String readUidUpper() {
  String uid = "";
  for (byte i = 0; i < rfid.uid.size; ++i) {
    if (rfid.uid.uidByte[i] < 0x10) uid += "0";
    uid += String(rfid.uid.uidByte[i], HEX);
  }
  uid.toUpperCase();
  return uid;
}

// === Scenario: Sens Input (Arduino -> Qt) ===
// Gate movement + buzzer during accepted access.
void moveServoWithBuzzer(int fromAngle, int toAngle) {
  int step = (toAngle >= fromAngle) ? 2 : -2;

  tone(BUZZER_PIN, 1200);
  for (int angle = fromAngle; angle != toAngle; angle += step) {
    gateServo.write(angle);
    delay(18);
  }
  gateServo.write(toAngle);
  delay(60);
  noTone(BUZZER_PIN);
}

void runBarrierCycle(const String &uid) {
  // One scan = one full barrier cycle.
  // Open, keep open briefly so the car can pass, then close.
  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print("Acces autorise");
  lcd.setCursor(0, 1);
  lcd.print("Ouverture...");
  moveServoWithBuzzer(SERVO_CLOSED_ANGLE, SERVO_OPEN_ANGLE);

  delay(1200);

  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print("Acces autorise");
  lcd.setCursor(0, 1);
  lcd.print("Fermeture...");
  moveServoWithBuzzer(SERVO_OPEN_ANGLE, SERVO_CLOSED_ANGLE);

  // Qt is the source of truth for count/history.
  Serial.println("RFID:" + uid);

  delay(400);
  updateDisplay();

  rfid.PICC_HaltA();
  rfid.PCD_StopCrypto1();
}
