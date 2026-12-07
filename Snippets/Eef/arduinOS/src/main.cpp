#include <Arduino.h>
#include <WString.h>
#include ".\commands\commands.hpp"


// strings for now should be char arrays
String inputBuffer = "";
String command = "";
String args[2]; // make 2 equal to biggest reqargs in commands.cpp
int argCount = 0;


// startup KhronOS
void setup() {
	Serial.begin(9600);
	Serial.println(F("Welcome to KhronOS"));
}

// run command
void executeCommand() {
	if (command == "") {
		command = inputBuffer;   
	}
	else if (inputBuffer != "") {
		args[argCount] = inputBuffer;
		argCount++;
	}
	inputBuffer = "";

	int i = findCommand(command);
	if (i >= 0 && commands[i]->reqArgs <= argCount) {
		commands[i]->execute(args);
	}
	else if (i >= 0) {
		commands[i]->failsave(1);
	}
	else {
		Serial.print(F("Command not found: "));
		Serial.println(command);
	}

	// clear buffers
	command = "";
	inputBuffer = "";
	for (int i = 0; i < argCount; i++) {
		args[i] = "";
	}
	argCount = 0;
	while (Serial.available()) {
		delayMicroseconds(1042);
		Serial.read();
	}
}

// main loop
void loop() {
	// cli
	while (Serial.available()) {
		char c = Serial.read();
		// end of line
		if (c == '\n' || c == '\r') {
			executeCommand();
		}
		else {
			// if space, words ended
			if (c == ' ') {
				// no command, make command
				if (command == "") {
					command = inputBuffer;
					inputBuffer = "";
				}
				// if command, add to arguments
				else {
					args[argCount] = inputBuffer;
					argCount++;
					inputBuffer = "";
				}
			}
			// else add to buffer
			else {
				inputBuffer += c;
			}
		}
	}
}
