// nog niet in gebruik

#include "filesystem.hpp"
#include <string.h>

static uint16_t fatAddress(uint8_t index) {
  return (uint16_t)index * FAT_ENTRY_SIZE;
}

static bool validFileCount(uint8_t count) {
  return count <= MAX_FILES;
}

static FATEntry readFATEntry(uint8_t index) {
  FATEntry entry;
  EEPROM.get(fatAddress(index), entry);
  return entry;
}

static void writeFATEntry(uint8_t index, const FATEntry& entry) {
  EEPROM.put(fatAddress(index), entry);
}

static void clearFATEntry(uint8_t index) {
  FATEntry empty;
  memset(&empty, 0, sizeof(empty));
  writeFATEntry(index, empty);
}

void initFileSystem() {
  // EEPROM is standaard 1024 bytes op Arduino Uno/Nano.
  // Controleer of deze indeling op het gebruikte board past.
  if (EEPROM.length() <= DATA_START) {
    Serial.println(F("Error: EEPROM is too small for this filesystem."));
    return;
  }

  uint8_t count = EEPROM.read(FILE_COUNT_ADDRESS);
  if (!validFileCount(count)) {
    // Eerste start: een lege FAT initialiseren.
    for (uint8_t i = 0; i < MAX_FILES; i++) {
      clearFATEntry(i);
    }
    EEPROM.update(FILE_COUNT_ADDRESS, 0);
  }
}

uint8_t getFileCount() {
  uint8_t count = EEPROM.read(FILE_COUNT_ADDRESS);
  if (!validFileCount(count)) {
    return 0;
  }
  return count;
}

int findFile(const char* name) {
  uint8_t count = getFileCount();

  for (uint8_t i = 0; i < count; i++) {
    FATEntry entry = readFATEntry(i);
    if (strncmp(entry.name, name, sizeof(entry.name)) == 0) {
      return (int)i;
    }
  }

  return -1;
}

// Zoek een vrije plek met first-fit. De FAT wordt hiervoor in RAM gesorteerd
// op beginadres; de volgorde van de echte FAT blijft ongewijzigd.
static int findFreeStart(uint16_t requestedSize, uint16_t& resultStart) {
  uint8_t count = getFileCount();
  FATEntry sorted[MAX_FILES];

  for (uint8_t i = 0; i < count; i++) {
    sorted[i] = readFATEntry(i);
  }

  for (uint8_t i = 0; i < count; i++) {
    for (uint8_t j = i + 1; j < count; j++) {
      if (sorted[j].start < sorted[i].start) {
        FATEntry temp = sorted[i];
        sorted[i] = sorted[j];
        sorted[j] = temp;
      }
    }
  }

  uint16_t candidate = DATA_START;

  for (uint8_t i = 0; i < count; i++) {
    if (sorted[i].start >= candidate &&
        (uint32_t)sorted[i].start - candidate >= requestedSize) {
      resultStart = candidate;
      return 0;
    }

    uint32_t end = (uint32_t)sorted[i].start + sorted[i].size;
    if (end > candidate && end <= 65535UL) {
      candidate = (uint16_t)end;
    }
  }

  if ((uint32_t)EEPROM.length() - candidate >= requestedSize) {
    resultStart = candidate;
    return 0;
  }

  return -1;
}

bool storeFile(const char* name, uint16_t size) {
  if (name == NULL || strlen(name) == 0 || strlen(name) > 11) {
    Serial.println(F("Error: filename must contain 1 to 11 characters."));
    return false;
  }

  if (size == 0) {
    Serial.println(F("Error: file size must be greater than zero."));
    return false;
  }

  if (EEPROM.length() <= DATA_START ||
      (uint32_t)size > (uint32_t)EEPROM.length() - DATA_START) {
    Serial.println(F("Error: file is too large for EEPROM."));
    return false;
  }

  uint8_t count = getFileCount();
  if (count >= MAX_FILES) {
    Serial.println(F("Error: FAT is full (maximum 10 files)."));
    return false;
  }

  if (findFile(name) >= 0) {
    Serial.println(F("Error: a file with this name already exists."));
    return false;
  }

  uint16_t start = 0;
  if (findFreeStart(size, start) < 0) {
    Serial.println(F("Error: not enough contiguous free space."));
    return false;
  }

  Serial.print(F("Send exactly "));
  Serial.print(size);
  Serial.println(F(" raw bytes now..."));

  // Lees exact het opgegeven aantal bytes. Dit werkt ook voor bytes met
  // waarde 0 en voor andere niet-printbare bytewaarden.
  for (uint16_t i = 0; i < size; i++) {
    while (Serial.available() == 0) {
      // Wacht op de volgende byte van de seriële verbinding.
    }

    int incoming = Serial.read();
    if (incoming < 0) {
      i--;
      continue;
    }
    EEPROM.update(start + i, (uint8_t)incoming);
  }

  // Eventuele restdata (bijvoorbeeld de afsluitende newline) verwijderen.
  while (Serial.available() > 0) {
    Serial.read();
  }

  FATEntry entry;
  memset(&entry, 0, sizeof(entry));
  strncpy(entry.name, name, sizeof(entry.name) - 1);
  entry.start = start;
  entry.size = size;

  // Eerst de entry opslaan en daarna het aantal bestanden bijwerken.
  writeFATEntry(count, entry);
  EEPROM.update(FILE_COUNT_ADDRESS, count + 1);

  Serial.print(F("File saved: "));
  Serial.print(name);
  Serial.print(F(" ("));
  Serial.print(size);
  Serial.println(F(" bytes)"));
  return true;
}

bool retrieveFile(const char* name) {
  int index = findFile(name);
  if (index < 0) {
    Serial.println(F("Error: file not found."));
    return false;
  }

  FATEntry entry = readFATEntry((uint8_t)index);
  Serial.print(F("Contents of "));
  Serial.println(entry.name);

  for (uint16_t i = 0; i < entry.size; i++) {
    uint8_t value = EEPROM.read(entry.start + i);
    Serial.write(value);
  }
  Serial.println();
  return true;
}

bool eraseFile(const char* name) {
  int index = findFile(name);
  if (index < 0) {
    Serial.println(F("Error: file not found."));
    return false;
  }

  uint8_t count = getFileCount();
  uint8_t lastIndex = count - 1;

  // Verwijder de entry door de laatste FAT-entry naar de vrijgekomen plek
  // te verplaatsen. De data zelf hoeft niet gewist te worden: de ruimte
  // wordt opnieuw beschikbaar doordat de FAT-entry verdwijnt.
  if ((uint8_t)index != lastIndex) {
    FATEntry lastEntry = readFATEntry(lastIndex);
    writeFATEntry((uint8_t)index, lastEntry);
  }

  clearFATEntry(lastIndex);
  EEPROM.update(FILE_COUNT_ADDRESS, count - 1);

  Serial.print(F("File erased: "));
  Serial.println(name);
  return true;
}

void listFiles() {
  uint8_t count = getFileCount();

  if (count == 0) {
    Serial.println(F("No files stored."));
    return;
  }

  Serial.println(F("Files:"));
  for (uint8_t i = 0; i < count; i++) {
    FATEntry entry = readFATEntry(i);
    Serial.print(entry.name);
    Serial.print(F(" - "));
    Serial.print(entry.size);
    Serial.println(F(" bytes"));
  }
}

uint16_t getLargestFreeBlock() {
  uint8_t count = getFileCount();
  FATEntry sorted[MAX_FILES];

  for (uint8_t i = 0; i < count; i++) {
    sorted[i] = readFATEntry(i);
  }

  for (uint8_t i = 0; i < count; i++) {
    for (uint8_t j = i + 1; j < count; j++) {
      if (sorted[j].start < sorted[i].start) {
        FATEntry temp = sorted[i];
        sorted[i] = sorted[j];
        sorted[j] = temp;
      }
    }
  }

  uint16_t largest = 0;
  uint16_t candidate = DATA_START;

  for (uint8_t i = 0; i < count; i++) {
    if (sorted[i].start >= candidate) {
      uint16_t gap = sorted[i].start - candidate;
      if (gap > largest) {
        largest = gap;
      }
    }

    uint32_t end = (uint32_t)sorted[i].start + sorted[i].size;
    if (end > candidate && end <= 65535UL) {
      candidate = (uint16_t)end;
    }
  }

  if (candidate <= EEPROM.length()) {
    uint16_t endGap = EEPROM.length() - candidate;
    if (endGap > largest) {
      largest = endGap;
    }
  }

  return largest;
}
