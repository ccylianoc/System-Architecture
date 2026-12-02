#pragma once

#include <Arduino.h>

class Command {
public:
    String name;
    int requiredArgs;

    virtual ~Command() = default;
    virtual void execute(String args[]) = 0;
};

class Store : public Command {
public:
    Store();
    // Maakt een bestand met naam arg1 en grootte arg2
    void execute(String args[]) override;
};

class Retrieve : public Command {
public:
    Retrieve();
    void execute(String args[]) override;
};

class Erase : public Command {
public:
    Erase();
    void execute(String args[]) override;
};

class Files : public Command {
public:
    Files();
    void execute(String args[]) override;
};

class List : public Command {
public:
    List();
    void execute(String args[]) override;
};

class Suspend : public Command {
public:
    Suspend();
    void execute(String args[]) override;
};

class Resume : public Command {
public:
    Resume();
    void execute(String args[]) override;
};

class Kill : public Command {
public:
    Kill();
    void execute(String args[]) override;
};