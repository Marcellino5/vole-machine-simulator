#pragma once
#include "VoleMachine.h"
#include "MachineSnapshot.h"
#include "Status.h"

class UserInterfaceManager
{
private:
    VoleMachine &machine;

public:
    UserInterfaceManager(VoleMachine &machine);
    void run();
    void displayMenu();
    void promptLoadProgram(); //
    void promptOverwriteRegister();
    void promptOverwriteMemoryCell();
    RunMode promptRunMode();
    bool promptExitOrReload();
    void WaitForEnter() const; //
    void display(const MachineSnapshot &snapshot) const;
    void displayStatus(const StepResult &result) const;
};