#pragma once

#include "FAT_IO.hpp"

class DataIO {
    // find start of data area (first free byte after the last FAT entry)
    const int dataStart = FAT_BASE + FAT_MAX_FILES * FATEntrySize;
public:
    int findSpace(int size); // first free byte for a file of `size` bytes
    bool writeData(int startPosition, const uint8_t* data, int size); // write `size` bytes of `data` to EEPROM starting at `startPosition`
    bool readData(int startPosition, uint8_t* data, int size); // read `size` bytes from EEPROM at `startPosition` into `data`
};

// make instance available to other files
extern DataIO dataIO;
