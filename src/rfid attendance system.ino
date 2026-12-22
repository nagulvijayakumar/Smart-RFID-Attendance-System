
#include <SPI.h>
#include <MFRC522.h>
#include <Wire.h>
#include <LiquidCrystal_I2C.h>

// ---------- Pin Configuration ----------
#define SS_PIN 10
#define RST_PIN 9

MFRC522 rfid(SS_PIN, RST_PIN);
LiquidCrystal_I2C lcd(0x27, 16, 2);

// ---------- Student Details ----------
struct Student {
  String uid;
  String name;
  bool attendanceMarked;
};

Student students[5] = {
  {"A1B2C3D4", "Student 1", false},
  {"11223344", "Student 2", false},
  {"55667788", "Student 3", false},
  {"99AABBCC", "Student 4", false},
  {"DDEEFF00", "Student 5", false}
};

// IMPORTANT: These are sample UIDs.
// Replace them with your actual RFID card UIDs.

// ---------- Setup ----------
void setup() {
  Serial.begin(9600);

  SPI.begin();
  rfid.PCD_Init();

  lcd.init();
  lcd.backlight();

  lcd.setCursor(0, 0);
  lcd.print("RFID Attendance");
  lcd.setCursor(0, 1);
  lcd.print("System Ready");

  delay(2000);

  // Excel logging header (PLX-DAQ compatible)
  Serial.println("CLEARDATA");
  Serial.println("LABEL,Date,Time,Student Name,RFID UID,Attendance Status");

  showReady();
}

// ---------- Main Loop ----------
void loop() {

  if (!rfid.PICC_IsNewCardPresent()) {
    return;
  }

  if (!rfid.PICC_ReadCardSerial()) {
    return;
  }

  String cardUID = "";

  for (byte i = 0; i < rfid.uid.size; i++) {
    if (rfid.uid.uidByte[i] < 0x10) {
      cardUID += "0";
    }

    cardUID += String(rfid.uid.uidByte[i], HEX);
  }

  cardUID.toUpperCase();

  Serial.print("Scanned UID: ");
  Serial.println(cardUID);

  checkStudent(cardUID);

  rfid.PICC_HaltA();
  rfid.PCD_StopCrypto1();

  delay(1000);
}

// ---------- Check Registered Student ----------
void checkStudent(String scannedUID) {

  for (int i = 0; i < 5; i++) {

    if (scannedUID == students[i].uid) {

      if (students[i].attendanceMarked) {

        lcd.clear();
        lcd.print("Already Marked");
        lcd.setCursor(0, 1);
        lcd.print(students[i].name);

        delay(2000);
        showReady();
        return;
      }

      students[i].attendanceMarked = true;

      lcd.clear();
      lcd.print("Welcome!");

      lcd.setCursor(0, 1);
      lcd.print(students[i].name);

      // Send attendance to Excel logging software
      Serial.print("DATA,DATE,TIME,");
      Serial.print(students[i].name);
      Serial.print(",");
      Serial.print(scannedUID);
      Serial.println(",Present");

      delay(2000);
      showReady();

      return;
    }
  }

  // Unknown RFID card
  lcd.clear();
  lcd.print("Unknown Card");
  lcd.setCursor(0, 1);
  lcd.print("Access Denied");

  Serial.print("Unknown RFID UID: ");
  Serial.println(scannedUID);

  delay(2000);
  showReady();
}

// ---------- LCD Ready Screen ----------
void showReady() {
  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print("Scan Your Card");
  lcd.setCursor(0, 1);
  lcd.print("Attendance");
}
