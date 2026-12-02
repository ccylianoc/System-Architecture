#include "Commands.hpp"

Store::Store() {
    name = "store";
    requiredArgs = 2;
}

void Store::execute(String args[]) {
    Serial.println(args[0] + " " + args[1]);
}

Retrieve::Retrieve() {
    name = "retrieve";
    requiredArgs = 1;
}

void Retrieve::execute(String args[]) {
    Serial.println(args[0]);
}

Erase::Erase() {
    name = "erase";
    requiredArgs = 1;
}

void Erase::execute(String args[]) {
    Serial.println(args[0]);
}

Files::Files() {
    name = "files";
    requiredArgs = 0;
}

void Files::execute(String args[]) {
    Serial.println(args[0]);
}

List::List() {
    name = "list";
    requiredArgs = 0;
}

void List::execute(String args[]) {
    Serial.println(args[0]);
}

Suspend::Suspend() {
    name = "suspend";
    requiredArgs = 0;
}

void Suspend::execute(String args[]) {
    Serial.println(args[0]);
}

Resume::Resume() {
    name = "resume";
    requiredArgs = 0;
}

void Resume::execute(String args[]) {
    Serial.println(args[0]);
}

Kill::Kill() {
    name = "kill";
    requiredArgs = 1;
}

void Kill::execute(String args[]) {
    Serial.println(args[0]);
}