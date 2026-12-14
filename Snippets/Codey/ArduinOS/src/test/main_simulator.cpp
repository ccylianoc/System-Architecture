// Serial monitor test kan je uitvoeren op https://wokwi.com/projects/383012495927762945 als je geen Arduino hebt
// 3 files gecombineerd want volgens mij ondersteunt het niet apart of ik ben dom (prob optie 2)

// Voorlopige checkpoint: 2

// command.hpp
#include <Arduino.h>
#include <EEPROM.h>

class Command {
public:
  String name;
  int requiredArgs;

  virtual void execute(String args[]) = 0;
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

// command.cpp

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

// Stubs
void Store::execute(String args[]) {
  Serial.print("STORE ");
  Serial.print(args[0]);
  Serial.print(" ");
  Serial.println(args[1]);
  Serial.println("");
}

void printCommands();
void Help::execute(String args[]) {
    Serial.println("HELP ");
    printCommands();
}

void Retrieve::execute(String args[]) {
  Serial.print("RETRIEVE ");
  Serial.println(args[0]);
  Serial.println("");
}

void Erase::execute(String args[]) {
  Serial.print("ERASE ");
  Serial.println(args[0]);
  Serial.println("");
}

void Files::execute(String args[]) {
  Serial.println("FILES");
  Serial.println("");
}

void Freespace::execute(String args[]) {
  Serial.print("FREESPACE ");
  Serial.print(EEPROM.length());
  Serial.println(" bytes");
  Serial.println("");
}

void Run::execute(String args[]) {
  Serial.print("RUN ");
  Serial.println(args[0]);
  Serial.println("");
}

void List::execute(String args[]) {
  Serial.println("LIST");
  Serial.println("");
}

void Suspend::execute(String args[]) {
  Serial.print("SUSPEND ");
  Serial.println(args[0]);
  Serial.println("");
}

void Resume::execute(String args[]) {
  Serial.print("RESUME ");
  Serial.println(args[0]);
  Serial.println("");
}

void Kill::execute(String args[]) {
  Serial.print("KILL ");
  Serial.println(args[0]);
  Serial.println("");
}

// Object van commands maken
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

// Pointers zetten in een array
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

// main.cpp

// max 3 tokens: command, arg 1 en arg 2.
String tokens[3];

int tokenNumber = 0;
Command* selectedCommand = NULL;
bool tooLong = false;
bool ignoreInput = false;

// Zoekt command dat bij de eerste token hoort, negeert hoofdletters
Command* findCommand(String commandName) {
  for (int i = 0; i < commandCount; i++) {
    if (commands[i]->name.equalsIgnoreCase(commandName)) {
      return commands[i];
    }
  }

  return NULL;
}

// Reset input zodat darna een nieuwe command ingevoerd kan worden
void resetInput() {
  for (int i = 0; i < 3; i++) {
    tokens[i] = "";
  }

  tokenNumber = 0;
  selectedCommand = NULL;
  tooLong = false;
  ignoreInput = false;
}

// Print de prompt zeer vanzelfsprekend
void printPrompt() {
  Serial.print("ArduinOS> ");
}

// Laat zien welke commando's beschikbaar zijn bij help en error
void printCommands() {
  Serial.println("Available commands:");

  for (int i = 0; i < commandCount; i++) {
    Serial.println(commands[i]->name);
  }
  Serial.println("");
}

// Verwerk token zodra er een line binnenkomt
void processToken() {
  // Lege token overslaan
  if (tokens[tokenNumber].length() == 0) {
    return;
  }

  // Eerste token is de naam van het command.
  if (tokenNumber == 0) {
    selectedCommand = findCommand(tokens[0]);

    // Print error als command niet bestaat
    if (selectedCommand == NULL) {
      Serial.print("Unknown command: ");
      Serial.println(tokens[0]);
      printCommands();
      resetInput();
      printPrompt();
      return;
    }
  }

  tokenNumber++;

  // Alle tokens zijn binnen dus command wordt uitgevoerd
  if (selectedCommand != NULL &&
      tokenNumber == selectedCommand->requiredArgs + 1) {
    selectedCommand->execute(tokens + 1);
    resetInput();
    printPrompt();
  }
}

// Als args niet kloppen (oftewel minder dan 3)
void finishLine() {
  if (selectedCommand != NULL && tokenNumber <= selectedCommand->requiredArgs) {
    Serial.println("");
    Serial.println("Error: invalid argument");
    resetInput();
    printPrompt();
  }
}

void setup() {
  Serial.begin(9600);

  Serial.println("===============================");
  Serial.println("          Made by Codey        ");
  Serial.println("       Welcome to ArduinOS     ");
  Serial.println("     Name subject to change    ");
  Serial.println("===============================");

  printPrompt();
}

void loop() {
  // Lees alleen tekens die al binnengekomen zijn.
  // De Arduino hoeft dus niet te wachten op een complete regel.
  while (Serial.available() > 0) {
    char c = Serial.read();

    // Spatie, tab, carriage return en newline sluiten een token af.
    if (c == ' ' || c == '\t' || c == '\r' || c == '\n') {
      if (!ignoreInput) {
        processToken();
      }

      if (c == '\r' || c == '\n') {
        if (!ignoreInput) {
          finishLine();
        }
        else {
          resetInput();
          printPrompt();
        }
      }
    }
    else {
      if (!ignoreInput) {
        if (tokens[tokenNumber].length() < 11) {
          tokens[tokenNumber] += c;
        }
        else {
          Serial.println("Error: token too long (expected 11)");
          Serial.println("");
          resetInput();
          ignoreInput = true;
        }
      }
    }
  }
}