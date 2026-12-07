#include <Arduino.h>
#include "FAT_IO.hpp"

FATEntries::FATEntries() {
    if (noOfFiles > FAT_MAX_FILES) {
        noOfFiles = 0;
        EEPROM.write(1, 0);
    }
}

int FATEntries::fileCount() const {
    return noOfFiles;
}

void FATEntries::writeFATEntry(int startPosition, const char* filename, int size) {
    strncpy(entry.filename, filename, 11);
    entry.filename[11] = '\0';
    entry.size = size;
    entry.startPosition = startPosition;
    EEPROM.put(FAT_BASE + noOfFiles * FATEntrySize, entry);
    noOfFiles++;
}

void FATEntries::readFATEntry(const char* filename, int& size, int& StartPosition) {
    for (int i = 0; i < noOfFiles; i++) {
        EEPROM.get(FAT_BASE + i * FATEntrySize, entry);
        if (strcmp(entry.filename, filename) == 0) {
            size = entry.size;
            StartPosition = entry.startPosition;
            return;
        }
    }
    size = -1;
    StartPosition = -1;
}

int FATEntries::findFATEntry(const char* filename) {
    for (int i = 0; i < noOfFiles; i++) {
        EEPROM.get(FAT_BASE + i * FATEntrySize, entry);
        if (strcmp(entry.filename, filename) == 0) {
            return i;
        }
    }
    return -1;
}

bool FATEntries::deleteFATEntry(const char* filename) {
    int i = findFATEntry(filename);
    if (i < 0) return false;
    // shift all entries after down by one slot
    for (int j = i; j < noOfFiles - 1; j++) {
        EEPROM.get(FAT_BASE + (j + 1) * FATEntrySize, entry);
        EEPROM.put(FAT_BASE + j * FATEntrySize, entry);
    }
    noOfFiles--;
    return true;
}

bool FATEntries::getEntry(int index, int& size, int& startPosition) {
    if (index < 0 || index >= noOfFiles) return false;
    EEPROM.get(FAT_BASE + index * FATEntrySize, entry);
    size = entry.size;
    startPosition = entry.startPosition;
    return true;
}

FATEntries FAT;
