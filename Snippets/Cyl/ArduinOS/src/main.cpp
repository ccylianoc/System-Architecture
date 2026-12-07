#include ".\commands\commands.hpp"

void setup() {
    Serial.begin(9600);
    Serial.println("Welcome to ArduinOS");
}

void loop(){
    char c;
    while (Serial.available()) {
        c = Serial.read();
        if (c == ' ' || c == '\r' || c == '\n') {}
        else {}
    }
}