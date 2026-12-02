#include <Arduino.h>
#include <WString.h>


// lines for help command // must line up with the commands array
const char* helplines[] = {
    "Help     | command*  | lists all commands and their functions or gives the function of a specific command",
    "template |           | testing command",
    "*optional argument"
};

const int helplinescount = sizeof(helplines) / sizeof(helplines[0]);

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


// template command 
class Template : public Command {
public:
    Template() {
        name = "template";
        reqArgs = 0;
    }
    void execute(String args[]) {
        Serial.println("Template command executed");
    }
    void failsave(int code) {
        Serial.println("Template command failed how did you even get here?");
    }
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
            Serial.println("available commands:");
            Serial.println("command  | arguments | function");
            Serial.println("---------|-----------|---------");
            for (int i = 0; i < helplinescount; i++) {
                Serial.println(helplines[i]);
            }
        }
        else {
            int i = findCommand(args[0]);
            if (i < 0) this->failsave(3);
            else {
                Serial.println("function of command " + args[0] + ":");
                Serial.println(helplines[i]);
                if (i == 0) Serial.println(helplines[helplinescount - 1]);

            }

        }
    }
    // failsave function when command wrongly executed, takes an error code as an argument
    void failsave(int code) {
        switch (code){
            case 1:
                Serial.println("wrong argument type");
                Serial.println(helplines[0]);
                break;
            case 2:
                Serial.println("too many arguments given");
                Serial.println(helplines[0]);
                break;
            case 3:
                Serial.println("command does not exist");
                break;
            default:
                Serial.println("help command failed");
        }
        
    }
};


// instantiate commands
Template templateCommand;
Help helpCommand;

// array of command pointers // must line up with the helplines array
Command* commands[] = {
    &helpCommand,
    &templateCommand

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