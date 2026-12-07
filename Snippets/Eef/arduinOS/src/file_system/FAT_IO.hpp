#pragma once

#include <EEPROM.h>

struct FATEntry {
    char filename[12];   // 12 bytes, null-terminated
    uint16_t size;       // 2 bytes, max 65535 bytes per file
    uint16_t startPosition; // 2 bytes, byte address where the file starts
};                       // 16 bytes, matches the EEPROM sheet
const int FATEntrySize = sizeof(FATEntry);
const int FAT_MAX_FILES = 10;
// make sure to start after noOfFiles counter
const int FAT_BASE = 2;

class FATEntries {
    // save the number of files in EEPROM address 1 
    // because address 0 is prone to corruption if the power is cut during a write operation according to google
    EERef noOfFiles = EEPROM[1];
    FATEntry entry;

public:
    FATEntries();
    void writeFATEntry(int startPosition, const char* filename, int size);
    void readFATEntry(const char* filename, int& size, int& StartPosition);
    int findFATEntry(const char* filename);
    bool getEntry(int index, int& size, int& startPosition); 
    bool deleteFATEntry(const char* filename); 
    int fileCount() const;             
};

// make instance available to other files
extern FATEntries FAT;