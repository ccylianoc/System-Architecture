// Serial monitor test kan je uitvoeren op https://wokwi.com/projects/383012495927762945 als je geen Arduino hebt
// 3 files gecombineerd want volgens mij ondersteunt het niet apart of ik ben dom (prob optie 2)
// SlopGPTmaxxed versie dus moet nog met de hand herschrijven ❤️

// Voorlopige checkpoint: 3

#include <Arduino.h>
#include <EEPROM.h>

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

class Command {
public:
  String name;
  int requiredArgs;

  virtual void execute(String args[]) = 0;
  virtual ~Command() {}
};

class Store : public Command {
public:
  Store();
  void execute(String args[]);
};

class Help : public Command {
public:
  Help();
  void execute(String args[]);
};

class Retrieve : public Command {
public:
  Retrieve();
  void execute(String args[]);
};

class Erase : public Command {
public:
  Erase();
  void execute(String args[]);
};

class Files : public Command {
public:
  Files();
  void execute(String args[]);
};

class Freespace : public Command {
public:
  Freespace();
  void execute(String args[]);
};

class Run : public Command {
public:
  Run();
  void execute(String args[]);
};

class List : public Command {
public:
  List();
  void execute(String args[]);
};

class Suspend : public Command {
public:
  Suspend();
  void execute(String args[]);
};

class Resume : public Command {
public:
  Resume();
  void execute(String args[]);
};

class Kill : public Command {
public:
  Kill();
  void execute(String args[]);
};

extern Command* commands[];
extern const int commandCount;
void printCommands();

Store::Store() {
  name = "store";
  requiredArgs = 2;
}

Help::Help() {
  name = "help";
  requiredArgs = 0;
}

Retrieve::Retrieve() {
  name = "retrieve";
  requiredArgs = 1;
}

Erase::Erase() {
  name = "erase";
  requiredArgs = 1;
}

Files::Files() {
  name = "files";
  requiredArgs = 0;
}

Freespace::Freespace() {
  name = "freespace";
  requiredArgs = 0;
}

Run::Run() {
  name = "run";
  requiredArgs = 1;
}

List::List() {
  name = "list";
  requiredArgs = 0;
}

Suspend::Suspend() {
  name = "suspend";
  requiredArgs = 1;
}

Resume::Resume() {
  name = "resume";
  requiredArgs = 1;
}

Kill::Kill() {
  name = "kill";
  requiredArgs = 1;
}

// STORE bestandsnaam grootte
// Na de commandoregel worden exact 'grootte' ruwe bytes gelezen.
void Store::execute(String args[]) {
  Serial.print("STORE ");
  Serial.print(args[0]);
  Serial.print(" ");
  Serial.print(args[1]);
  Serial.println(" ");
  long requestedSize = args[1].toInt();

  if (requestedSize <= 0 || requestedSize > 65535L) {
    Serial.println(F("Error: invalid file size."));
    return;
  }

  storeFile(args[0].c_str(), (uint16_t)requestedSize);
}

void Help::execute(String args[]) {
  Serial.print("HELP");
  Serial.println("");
  Serial.println("Available commands:");
  printCommands();
}

// RETRIEVE bestandsnaam
void Retrieve::execute(String args[]) {
  retrieveFile(args[0].c_str());
}

// ERASE bestandsnaam
void Erase::execute(String args[]) {
  eraseFile(args[0].c_str());
}

// FILES
void Files::execute(String args[]) {
  listFiles();
}

// FREESPACE toont het grootste aaneengesloten vrije gebied.
void Freespace::execute(String args[]) {
  Serial.print("Largest free block: ");
  Serial.print(getLargestFreeBlock());
  Serial.println(" byte(s)");
}

// De volgende commando's horen bij latere checkpoints.
void Run::execute(String args[]) {
  Serial.print("RUN ");
  Serial.println(args[0]);
}

void List::execute(String args[]) {
  Serial.println("LIST");
}

void Suspend::execute(String args[]) {
  Serial.print("SUSPEND ");
  Serial.println(args[0]);
}

void Resume::execute(String args[]) {
  Serial.print("RESUME ");
  Serial.println(args[0]);
}

void Kill::execute(String args[]) {
  Serial.print("KILL ");
  Serial.println(args[0]);
}

Store storeCommand;
Help helpCommand;
Retrieve retrieveCommand;
Erase eraseCommand;
Files filesCommand;
Freespace freespaceCommand;
Run runCommand;
List listCommand;
Suspend suspendCommand;
Resume resumeCommand;
Kill killCommand;

Command* commands[] = {
  &storeCommand,
  &helpCommand,
  &retrieveCommand,
  &eraseCommand,
  &filesCommand,
  &freespaceCommand,
  &runCommand,
  &listCommand,
  &suspendCommand,
  &resumeCommand,
  &killCommand
};

const int commandCount = 11;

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

  Serial.print("Send exactly ");
  Serial.print(size);
  Serial.println(" raw bytes now...");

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

  Serial.print("File saved: ");
  Serial.print(name);
  Serial.print(" (");
  Serial.print(size);
  Serial.println(" bytes)");
  return true;
}

bool retrieveFile(const char* name) {
  int index = findFile(name);
  if (index < 0) {
    Serial.println(F("Error: file not found."));
    return false;
  }

  FATEntry entry = readFATEntry((uint8_t)index);
  Serial.print("Contents of ");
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

  Serial.print("File erased: ");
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
    Serial.print(" - ");
    Serial.print(entry.size);
    Serial.println(" byte(s)");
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

// Maximaal drie tokens: commando, argument 1 en argument 2.
String tokens[3];
int tokenNumber = 0;
Command* selectedCommand = NULL;
bool ignoreInput = false;
bool previousWasCR = false;

Command* findCommand(String commandName) {
  for (int i = 0; i < commandCount; i++) {
    if (commands[i]->name.equalsIgnoreCase(commandName)) {
      return commands[i];
    }
  }
  return NULL;
}

void resetInput() {
  for (int i = 0; i < 3; i++) {
    tokens[i] = "";
  }
  tokenNumber = 0;
  selectedCommand = NULL;
  ignoreInput = false;
}

void printPrompt() {
  Serial.print("ArduinOS> ");
}

void printCommands() {
  for (int i = 0; i < commandCount; i++) {
    Serial.println(commands[i]->name);
  }
}

void processToken() {
  if (tokenNumber >= 3) {
    Serial.println(F("Error: too many arguments."));
    ignoreInput = true;
    return;
  }

  if (tokens[tokenNumber].length() == 0) {
    return;
  }

  if (tokenNumber == 0) {
    selectedCommand = findCommand(tokens[0]);
    if (selectedCommand == NULL) {
      Serial.print("Unknown command: ");
      Serial.println(tokens[0]);
      Serial.println("Available commands:");
      printCommands();
      ignoreInput = true;
      return;
    }
  }

  tokenNumber++;
}

// Commando pas uitvoeren nadat de volledige regel is ontvangen.
// Dit is belangrijk voor STORE: de newline moet eerst verwerkt zijn,
// daarna kan STORE de ruwe bestandsbytes uit Serial lezen.
void finishLine() {
  // Het laatste token is al afgesloten door processToken() in loop().
  if (ignoreInput) {
    resetInput();
    printPrompt();
    return;
  }

  if (tokenNumber == 0) {
    printPrompt();
    return;
  }

  if (selectedCommand == NULL ||
      tokenNumber != selectedCommand->requiredArgs + 1) {
    Serial.println(F("Error: invalid number of arguments."));
    resetInput();
    printPrompt();
    return;
  }

  selectedCommand->execute(tokens + 1);
  resetInput();
  printPrompt();
}

void setup() {
  Serial.begin(9600);
  initFileSystem();

  Serial.println(F("==============================="));
  Serial.println(F("          Made by Codey        "));
  Serial.println(F("       Welcome to ArduinOS     "));
  Serial.println(F("     Name subject to change    "));
  Serial.println(F("==============================="));

  printPrompt();
}

void loop() {
  while (Serial.available() > 0) {
    char c = (char)Serial.read();

    // Serial Monitor kan CR+LF sturen. Verwerk die als één newline.
    if (c == '\n' && previousWasCR) {
      previousWasCR = false;
      continue;
    }

    if (c == '\r' || c == '\n') {
      processToken();
      finishLine();
      previousWasCR = (c == '\r');
    }
    else if (c == ' ' || c == '\t') {
      processToken();
      previousWasCR = false;
    }
    else {
      previousWasCR = false;

      if (!ignoreInput) {
        if (tokenNumber < 3 && tokens[tokenNumber].length() < 11) {
          tokens[tokenNumber] += c;
        }
        else {
          Serial.println(F("Error: token too long or too many tokens."));
          ignoreInput = true;
        }
      }
    }
  }
}
