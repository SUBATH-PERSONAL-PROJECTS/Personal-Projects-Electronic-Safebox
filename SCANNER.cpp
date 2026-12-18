#include <Arduino.h>
#include "SCANNER.h"

#include <SPI.h>
#include <MFRC522.h>

bool keyDetected = false;

#define SS_PIN 10     // RC522 SDA / chip select
#define RST_PIN 9     // RC522 RST

MFRC522 mfrc522(SS_PIN, RST_PIN); // Reader object

// PCD = the reader (the RC522 board).
// PICC = the card or tag you scan.
// UID = the card’s unique ID number.

void initialize_ScannerPins(void){
  SPI.begin();

  mfrc522.PCD_Init(); // Reader initialization
  mfrc522.PCD_DumpVersionToSerial();

  //mfrc522.PCD_AntennaOn(); // Turn reader's radio field on
  //mfrc522.PCD_SetAntennaGain(mfrc522.RxGain_avg); // Initialize default gain
  mfrc522.PCD_SetAntennaGain(mfrc522.RxGain_max);

}

void detect_Card(void){

  if(!mfrc522.PICC_IsNewCardPresent()) return;   // no card near the reader
  if(!mfrc522.PICC_ReadCardSerial()) return;     // read failed, try again next loop

  keyDetected = true;              // only set after a successful read

  mfrc522.PICC_HaltA();            // stop talking to the card
  mfrc522.PCD_StopCrypto1();       // end the secure connection

}

