#pragma once
#include <Arduino.h>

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