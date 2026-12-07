#include <Arduino.h>
#include <WString.h>
#include ".\file_system\FAT_IO.hpp"
#include ".\file_system\data_IO.hpp"

// lines for help command // must line up with the commands array
static const char helplineHelp[] PROGMEM = "Help     | command*   | lists all commands and their functions or gives the function of a specific command";
static const char helplineStore[] PROGMEM = "store    | file, size | stores a file with a specified name and size";
static const char helplineRetrieve[] PROGMEM = "retrieve | file       | retrieves a file with a specified name";
static const char helplineErase[] PROGMEM = "erase    | file       | erases a file with a specified name";
static const char helplineOptional[] PROGMEM = "*optional argument";

// pointer table matching the commands order, for index access
static const char* const helplines[] PROGMEM = {
    helplineHelp,
    helplineStore,
    helplineRetrieve,
    helplineErase,
    helplineOptional
};

const int helplinescount = sizeof(helplines) / sizeof(helplines[0]);

// print a string from flash (pointer comes from a PROGMEM array), then a newline
void printPgmLine(const char* s) {
    char c;
    do {
        c = pgm_read_byte(s++); // walk the string, byte by byte, through flash
        Serial.write(c);
    } while (c != '\0');
    Serial.println();
}

// declare functions
extern int findCommand(String name);


// abstract command class
class Command { 
public:
    String name;
    int reqArgs;
    virtual void execute(String args[]) = 0;
    virtual void failsave(int code) =0; 
    virtual ~Command() {}
};


// help command 
class Help : public Command {
public:
    Help() {
        name = "help";
        reqArgs = 0;
    }
    void execute(String args[]) {
        if (args[0] == "") {
            Serial.println(F("available commands:"));
            Serial.println(F("command  | arguments  | function"));
            Serial.println(F("---------|------------|---------"));
            for (int i = 0; i < helplinescount; i++) {
                printPgmLine(helplines[i]);
            }
        }
        else {
            int i = findCommand(args[0]);
            if (i < 0) this->failsave(3);
            else {
                Serial.println("function of command " + args[0] + ":");
                printPgmLine(helplines[i]);
                if (i == 0) printPgmLine(helplines[helplinescount - 1]);

            }

        }
    }
    // failsave function when command wrongly executed, takes an error code as an argument
    void failsave(int code) {
        switch (code){
            case 1:
                Serial.println(F("wrong argument type"));
                printPgmLine(helplines[0]);
                break;
            case 2:
                Serial.println(F("too many arguments given"));
                printPgmLine(helplines[0]);
                break;
            case 3:
                Serial.println(F("command does not exist"));
                break;
            default:
                Serial.println(F("help command failed"));
        }
        
    }
};
class store : public Command {
public:
    store() {
        name = "store";
        reqArgs = 2;
    }
    void execute(String args[]) {
        String filename = args[0];
        if (filename.length() > 11) {
            failsave(3); // filename too long
            return;
        }
        int size = args[1].toInt();
        if (FAT.findFATEntry(filename.c_str()) != -1) {
            failsave(4); // file already exists
            return;
        } else {
            if (size <= 0) {
                failsave(2); // invalid size or wrong argument type
                return;
            } else {
                int startPosition = dataIO.findSpace(size);
                if (startPosition == -1) {
                    failsave(5); // no space found
                    return;
                } else {
                    FAT.writeFATEntry(startPosition, filename.c_str(), size);
                    Serial.println("space found please send " + String(size) + " bytes of data to store in file " + filename);
                    uint8_t* data = new uint8_t[size];
                    for (int i = 0; i < size; i++) {
                        while (Serial.available() == 0) {
                            // wait for data to be available
                        }
                        data[i] = Serial.read();
                    }
                    while (Serial.available() > 0) {
                        Serial.read(); // clear any extra data
                    }
                    dataIO.writeData(startPosition, data, size); // write data to EEPROM
                    Serial.println("store command executed: file " + filename + " of size " + String(size));
                    delete[] data;
                }
            }
        }
    }
    void failsave(int code) {
        switch (code) {
            case 1:
                Serial.println(F("not enough arguments given"));
                break;
            case 2:
                Serial.println(F("wrong argument type: size must be a positive integer above 0 and below 1024"));
                break;
            case 3:
                Serial.println(F("store command failed: filename too long, must be 11 characters or less"));
                break;
            case 4:
                Serial.println(F("store command failed: file already exists"));
                break;
            case 5:
                Serial.println(F("store command failed: no space found for file of given size"));
                break;
            default:
                Serial.println(F("store command failed"));
        }
    }
};
class retrieve : public Command {
public:
    retrieve() {
        name = "retrieve";
        reqArgs = 1;
    }
    void execute(String args[]) {
        String filename = args[0];
        if (filename.length() > 11) {
            failsave(3); // filename too long
            return;
        }
        int size, startPosition;
        FAT.readFATEntry(filename.c_str(), size, startPosition);
        if (size == -1 || startPosition == -1) {
            failsave(4); // file not found
            return;
        } else {
            Serial.println("retrieve command executed: file " + filename + " of size " + String(size) + " at start position " + String(startPosition));
            uint8_t* data = new uint8_t[size];
            if (dataIO.readData(startPosition, data, size)) {
                Serial.write(data, size); // send the whole file in one go
            } 
            delete[] data;
        }
    }
    void failsave(int code) {
        switch (code) {
            case 1:
                Serial.println(F("retrieve command failed: not enough arguments given"));
                break;
            case 2:
                Serial.println(F("retrieve command failed: wrong argument type"));
                break;
            case 3:
                Serial.println(F("retrieve command failed: filename too long, must be 11 characters or less"));
                break;
            case 4:
                Serial.println(F("retrieve command failed: file not found"));
                break;
            default:
                Serial.println(F("retrieve command failed"));
        }
    }
};
class erase : public Command {
public:
    erase() {
        name = "erase";
        reqArgs = 1;
    }
    void execute(String args[]) {
        String filename = args[0];
        if (filename.length() > 11) {
            failsave(3); // filename too long
            return;
        }
        if (FAT.deleteFATEntry(filename.c_str())) {
            Serial.println("erase command executed: file " + filename + " deleted");
        } else {
            failsave(4); // file not found
        }
    }
    void failsave(int code) {
        switch (code) {
            case 1:
                Serial.println(F("erase command failed: not enough arguments given"));
                break;
            case 2:
                Serial.println(F("erase command failed: wrong argument type"));
                break;
            case 3:
                Serial.println(F("erase command failed: filename too long, must be 11 characters or less"));
                break;
            case 4:
                Serial.println(F("erase command failed: file not found"));
                break;
            default:
                Serial.println(F("erase command failed"));
        }
    }
};



// instantiate commands
Help helpCommand;
store storeCommand;
retrieve retrieveCommand;
erase eraseCommand;

// array of command pointers // must line up with the helplines array
Command* commands[] = {
    &helpCommand,
    &storeCommand,
    &retrieveCommand,
    &eraseCommand

};

// calculate the number of commands
const int commandCount = sizeof(commands) / sizeof(commands[0]);

// find a command by name;
int findCommand(String name) {
	for (int i = 0; i < commandCount; i++) {
		if (commands[i]->name.equalsIgnoreCase(name)) {
			return i;
		}
	}
	return -1;
}