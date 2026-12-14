// nog niet in gebruik

#pragma once
#include <Arduino.h>
#include <EEPROM.h>
#include <stdint.h>

// Checkpoint 3: EEPROM-bestandssysteem voor Arduino Uno/Nano.
// De eerste 160 bytes bevatten 10 FAT-entries; byte 160 bevat het aantal bestanden.
// Bestandsdata begint op byte 161.
const uint8_t MAX_FILES = 10;
const uint16_t FAT_ENTRY_SIZE = 16;
const uint16_t FILE_COUNT_ADDRESS = MAX_FILES * FAT_ENTRY_SIZE;
const uint16_t DATA_START = FILE_COUNT_ADDRESS + 1;

struct FATEntry {
  char name[12];       // Maximaal 11 tekens + afsluitende nul
  uint16_t start;      // Beginadres in EEPROM
  uint16_t size;       // Bestandsgrootte in bytes
};

void initFileSystem();
uint8_t getFileCount();
int findFile(const char* name);
bool storeFile(const char* name, uint16_t size);
bool retrieveFile(const char* name);
bool eraseFile(const char* name);
void listFiles();
uint16_t getLargestFreeBlock();
