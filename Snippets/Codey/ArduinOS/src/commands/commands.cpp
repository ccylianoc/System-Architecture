#include <Arduino.h>
#include <EEPROM.h>
#include "commands.hpp"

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