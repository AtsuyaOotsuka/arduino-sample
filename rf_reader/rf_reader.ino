#include <SPI.h>
#include <MFRC522.h>

#define RST_PIN 9  // Reset pin
#define SS_PIN 10  // Slave select pin

const char* ok = "0335BB0C";

MFRC522 rfid(SS_PIN, RST_PIN); // Create an instance of the MFRC522 library

void setup() {
  Serial.begin(9600);
  while (!Serial);

  SPI.begin();      // Initialize SPI bus
  rfid.PCD_Init();  // Initialize RFID reader

  Serial.println("RC522 RFID Reader Initialized");
}

void loop() {
  // Check for a new card
  if (!rfid.PICC_IsNewCardPresent() || !rfid.PICC_ReadCardSerial()) {
    return;
  }

  // Serial.println("Card detected:");

  // Print the UID of the card
  // Serial.print("UID: ");
  // for (byte i = 0; i < rfid.uid.size; i++) {
  //   Serial.print(rfid.uid.uidByte[i] < 0x10 ? " 0" : " ");
  //   Serial.print(rfid.uid.uidByte[i], HEX);
	// 	// Serial.print(rfid.uid.uidByte[i]);
  // }
  // Serial.println();
	char uid[32] = {0};
	char *p = uid;

	for (byte i = 0; i < rfid.uid.size; i++) {
			sprintf(p, "%02X", rfid.uid.uidByte[i]);
			p += 2;
	}

	Serial.println(uid);

	if (strcmp(ok, uid) == 0) {

			Serial.println("OK");

	}

  rfid.PICC_HaltA(); // Halt the card
}
