#ifndef SCANNER_H
#define SCANNER_H

#include <SPI.h>
#include <MFRC522.h>

extern bool keyDetected;
void initialize_ScannerPins(void);
void detect_Card(void);

#endif