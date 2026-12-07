#include <arduino.h>
#include <EEPROM.h>
#include "data_IO.hpp"
#include "FAT_IO.hpp"

int DataIO::findSpace(int size) {
    // number of files in FAT
    int n = FAT.fileCount();
    const int eepromEnd = (int)EEPROM.length();
    // if empty, check if there is enough space at the start of the data area
    if (n == 0) {
        if (eepromEnd - dataStart >= size) return dataStart;
        return -1;
    }
    // sort the FAT entries by start position
    int addr[FAT_MAX_FILES];
    int len[FAT_MAX_FILES];
    for (int i = 0; i < n; i++) {
        FAT.getEntry(i, len[i], addr[i]);
    }
    // insertion sort by start address
    for (int i = 1; i < n; i++) {
        int ta = addr[i], tl = len[i];
        int j = i - 1;
        while (j >= 0 && addr[j] > ta) {
            addr[j + 1] = addr[j];
            len[j + 1] = len[j];
            j--;
        }
        addr[j + 1] = ta;
        len[j + 1] = tl;
    }

    // check for space before the first file
    if (addr[0] - dataStart >= size) return dataStart;
    // check for space between files
    for (int i = 0; i < n - 1; i++) {
        int endOfFileI = addr[i] + len[i];
        if (addr[i + 1] - endOfFileI >= size) return endOfFileI;
    }
    // check for space after the last file
    {
        int lastEnd = addr[n - 1] + len[n - 1];
        if (eepromEnd - lastEnd >= size) return lastEnd;
    }
    return -1; // no space found
}

bool DataIO::writeData(int startPosition, const uint8_t* data, int size) {
    const int eepromEnd = (int)EEPROM.length();
    if (startPosition < dataStart || startPosition + size > eepromEnd) return false;
    for (int i = 0; i < size; i++) {
        EEPROM.write(startPosition + i, data[i]);
    }
    return true;
}

bool DataIO::readData(int startPosition, uint8_t* data, int size) {
    const int eepromEnd = (int)EEPROM.length();
    if (startPosition < dataStart || startPosition + size > eepromEnd) return false;
    for (int i = 0; i < size; i++) {
        data[i] = EEPROM.read(startPosition + i);
    }
    return true;
}

DataIO dataIO;
