#include <Arduino.h>
#include "commands/commands.cpp"
// Voorlopige checkpoint: 2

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