#pragma once

#include <Arduino.h>
// declare command class
class Command {
    public:
        String name;
        int reqArgs;
    
        virtual void execute(String args[]) = 0;
        virtual void failsave(int code) = 0;
        virtual ~Command() {}
    };
// declare commands
extern Command* commands[];
extern const int commandCount;
// declare findCommand function
extern int findCommand(String name);