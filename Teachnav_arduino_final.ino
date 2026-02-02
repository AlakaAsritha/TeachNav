#include <SPI.h>
#include <MFRC522.h>

#define SS_PIN 10
#define RST_PIN 9

MFRC522 rfid(SS_PIN, RST_PIN);

const String location = "Lab Block 304";

const byte knownUIDs[][4] = {
  {0x93, 0xA6, 0x91, 0x13},  // UID for Teacher 1
  {0x23, 0x53, 0x12, 0x28}   // UID for Teacher 2
};

const char* teacherNames[] = {
  "Dr. Abhay Kumar",
  "Dr. Vaishali Thakur"
};

const int numTeachers = sizeof(knownUIDs) / sizeof(knownUIDs[0]);

void setup() {
  Serial.begin(9600);
  SPI.begin();
  rfid.PCD_Init();
  Serial.println("RC522 Module Initialized. Bring a card near the reader...");
}

void loop() {
  if (!rfid.PICC_IsNewCardPresent()) return;
  if (!rfid.PICC_ReadCardSerial()) return;

  Serial.print("Card UID: ");
  for (byte i = 0; i < rfid.uid.size; i++) {
    Serial.print(rfid.uid.uidByte[i] < 0x10 ? " 0" : " ");
    Serial.print(rfid.uid.uidByte[i], HEX);
  }
  Serial.println();

 
  bool found = false;
  for (int i = 0; i < numTeachers; i++) {
    bool match = true;
    for (int j = 0; j < 4; j++) {
      if (rfid.uid.uidByte[j] != knownUIDs[i][j]) {
        match = false;
        break;
      }
    }

    if (match) {
      Serial.print("Teacher: ");
      Serial.println(teacherNames[i]);
      Serial.print("Location: ");
      Serial.println(location);
      found = true;
      break;
    }
  }

  if (!found) {
    Serial.println("Unknown card detected.");
  }

  rfid.PICC_HaltA();
  delay(1000);
}
