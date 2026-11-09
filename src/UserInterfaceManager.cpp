#include "UserInterfaceManager.h"
#include "iostream"
using namespace std;
UserInterfaceManager::UserInterfaceManager(VoleMachine &machine) : machine(machine) {}
void UserInterfaceManager::run()
{
    bool exit = false;
    while (!exit)
    {
        displayMenu();
        int choice;
        cin >> choice;
        switch (choice)
        {
        case 1:
            promptLoadProgram();
            break;
        case 2:
            promptOverwriteRegister();
            break;
        case 3:
            promptOverwriteMemoryCell();
            break;
        case 4:
        {
            RunMode mode = promptRunMode();
            if (mode == RunMode::STEP)
            {
                StepResult result = machine.step();
                displayStatus(result);
            }
            else
            {
                StepResult result = machine.runAll();
                displayStatus(result);
            }
            break;
        }
        case 5:
        {
            display(machine.getSnapshot());
            break;
        }
        case 6:
            machine.resetCPU();
            cout << "CPU reset." << endl;
            break;
        case 7:
            exit = promptExitOrReload();
            break;
        default:
            cout << "Invalid choice. Please try again." << endl;
        }
        WaitForEnter();
    }
}
void UserInterfaceManager::displayMenu()
{
    cout << "Menu:" << endl;
    cout << "1. Load Program" << endl;
    cout << "2. Overwrite Register" << endl;
    cout << "3. Overwrite Memory Cell" << endl;
    cout << "4. Run Program" << endl;
    cout << "5. display program" << endl;
    cout << "6. Reset CPU" << endl;
    cout << "7. Exit" << endl;
}
void UserInterfaceManager::promptOverwriteRegister()
{
    cout << "Enter register index (1-16): ";
    int index;
    cin >> index;
    cout << "Enter value (1-254): ";
    int value;
    cin >> value;
    StepResult result = machine.setRegister(index, value);
    displayStatus(result);
}
void UserInterfaceManager::promptOverwriteMemoryCell()
{
    cout << "Enter memory cell address (0-255): ";
    int address;
    cin >> address;
    cout << "Enter value (0-255): ";
    int value;
    cin >> value;
    StepResult result = machine.setMemoryCell(address, value);
    displayStatus(result);
}
RunMode UserInterfaceManager::promptRunMode()
{
    cout << "Select run mode:" << endl;
    cout << "1. Step" << endl;
    cout << "2. Run All" << endl;
    int choice;
    cin >> choice;
    return (choice == 1) ? RunMode::STEP : RunMode::ALL;
}
void UserInterfaceManager::displayStatus(const StepResult &result) const
{
    if (result.isOk())
    {
        cout << "Operation successful." << endl;
    }
    else
    {
        cout << "Error: " << result.message << endl;
    }
}
void UserInterfaceManager::display(const MachineSnapshot &snapshot) const
{
    cout << "CPU State:" << endl;
    cout << "Program Counter: " << snapshot.programCounter << endl;
    cout << "Registers: ";
    for (int i = 0; i < snapshot.registers.size(); ++i)
    {
        cout << "Address " << i << ": " << static_cast<int>(snapshot.registers[i]) << endl;
    }
    cout << endl;

    cout << "Memory State:" << endl;
    for (int i = 0; i < snapshot.memory.size(); ++i)
    {
        cout << "Address " << i << ": " << static_cast<int>(snapshot.memory[i]) << endl;
    }
    cout << endl;
    cout << "Screen Output: " << snapshot.screenOutput << endl;
    cout << endl;
    cout << "Instruction Register: " << snapshot.instructionRegister << endl;
    cout << endl;
    cout << "Halted: " << (snapshot.halted ? "Yes" : "No") << endl;
}
bool UserInterfaceManager::promptExitOrReload()
{
    cout << "Do you want to exit or reload the program? (e/r): ";
    char choice;
    cin >> choice;
    return (choice == 'e' || choice == 'E') ? true : false;
}
