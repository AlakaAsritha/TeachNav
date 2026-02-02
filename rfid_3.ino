#include <SPI.h>
#include <MFRC522.h>

#define SS_PIN 10
#define RST_PIN 7

MFRC522 rfid(SS_PIN, RST_PIN);

void setup() {
  Serial.begin(9600);
  SPI.begin();
  rfid.PCD_Init();
  Serial.println("RC522 Module Initialized. Bring a card near the reader...");
}

void loop() {
  if (!rfid.PICC_IsNewCardPresent()) {
    Serial.println("No new card...");
    delay(500);
    return;
  }

  if (!rfid.PICC_ReadCardSerial()) {
    Serial.println("Card detected, but UID read failed.");
    return;
  }

  Serial.print("Card UID: ");
  for (byte i = 0; i < rfid.uid.size; i++) {
    Serial.print(rfid.uid.uidByte[i] < 0x10 ? " 0" : " ");
    Serial.print(rfid.uid.uidByte[i], HEX);
  }
  Serial.println();
  delay(1000);
}
