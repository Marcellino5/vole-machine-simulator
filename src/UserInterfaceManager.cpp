#include "UserInterfaceManager.h"
#include <iomanip>
#include <iostream>
#include <limits>
#include <cctype>

using namespace std;

UserInterfaceManager::UserInterfaceManager(VoleMachine &machine) : machine(machine) {}
void UserInterfaceManager::run()
{
    bool exit = false;
    while (!exit)
    {
        displayMenu();
        int choice;
        if (!(cin>>choice)) {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "Invalid input. Please enter a number." << endl;
            continue;
        }

        switch (choice)
        {
        case 1:
            promptLoadProgram();
            display(machine.getSnapshot());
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
            display(machine.getSnapshot());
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
            machine.resetAll();
            cout << "Machine reset." << endl;
            break;
        case 8:
            exit = promptExitOrReload();
            break;
        default:
            cout << "Invalid choice. Please try again." << endl;
        }
        if (!exit)
            WaitForEnter();
    }
}
void UserInterfaceManager::displayMenu()
{
    cout << "\n==========================================\n";
    cout << "        VOLE MACHINE CONTROL PANEL        \n";
    cout << "==========================================\n";

    cout << "1. Load Program File\n";
    cout << "2. Overwrite Register\n";
    cout << "3. Overwrite Memory Cell\n";
    cout << "4. Run Program (Step / Run All)\n";
    cout << "5. Display Machine State (Snapshot)\n";
    cout << "6. Reset CPU\n";
    cout << "7. Reset Machine\n";
    cout << "8. Exit\n";
    cout << "==========================================\n";
    cout << "Choice > ";
}

void UserInterfaceManager::promptLoadProgram() {
    string filename;
    int startAddress = 0;

    cout << "Enter program file path: ";

    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    getline(cin,filename);

    cout << "Enter start memory address (decimal, 0-254): ";
    cin>>startAddress;

    StepResult result = machine.loadProgramFile(filename,startAddress);
    displayStatus(result);
}

void UserInterfaceManager::promptOverwriteRegister()
{
    cout << "Enter register index (0-15): ";
    int index;
    cin >> index;
    cout << "Enter value (0-255): ";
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
    cout << "\nSelect run mode:" << endl;
    cout << "1. Step" << endl;
    cout << "2. Run All" << endl;
    cout << "> ";
    int choice;
    cin >> choice;
    return (choice == 1) ? RunMode::STEP : RunMode::ALL;
}

void UserInterfaceManager::WaitForEnter() const {
    cout << "\nPress ENTER to continue...";
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    cin.get();
}

void UserInterfaceManager::displayStatus(const StepResult &result) const
{
    if (result.isOk())
    {
        cout << "\n[SUCCESS]: " << (result.message.empty() ? "Operation successful." : result.message) << endl;
    }
    else
    {
        cout << "\n[ERROR]: " << result.message << endl;
    }
}
void UserInterfaceManager::display(const MachineSnapshot &snapshot) const
{
    cout << "\n================= MACHINE SNAPSHOT =================\n";
    cout << "CPU Status : " << (snapshot.halted ? "HALTED" : "RUNNING") << endl;
    cout << "PC         : 0x" << hex << uppercase << setfill('0') << setw(2) << static_cast<int>(snapshot.programCounter) << endl;
    cout << "IR         : 0x" << hex << uppercase << setfill('0') << setw(4) << snapshot.instructionRegister << dec << endl;

    cout << "\n--- REGISTERS ---\n";
    for (int i = 0; i < snapshot.registers.size(); ++i)
    {
        cout << "R" << hex << i << ": 0x" << setfill('0') << setw(2) << static_cast<int>(snapshot.registers[i]) << "  ";
        if ((i+1)%4 == 0) cout << endl;
    }

    cout << "\n--- SCREEN OUTPUT ---\n";
    if (snapshot.screenOutput.empty()) {
        cout << "[Empty]" << endl;
    }
    else {
        cout << snapshot.screenOutput << endl;
    }

    cout << "\n--- NON-ZERO MEMORY ---\n";
    bool empty = true;
    for (int i = 0; i < snapshot.memory.size(); ++i)
    {
        if (snapshot.memory[i]!=0) {
            cout << "[" << hex << setfill('0') << setw(2) << i << "]: 0x"
            << setfill('0') << setw(2) << static_cast<int>(snapshot.memory[i]) << "  ";
            empty = false;
        }
    }
    if (empty) cout << "[ALL cells 0x00]";
    cout << "\n====================================================\n" << dec;
}
bool UserInterfaceManager::promptExitOrReload()
{
    while (true) {
        cout << "Do you want to exit or reload the program? (e/r): ";
        char choice;
        cin >> choice;
        choice = std::tolower(choice); //if user enter capital letter

        if (choice == 'e') return true;
        if (choice == 'r') return false;

        cout << "Invalid choice. Please enter 'e' to exit or 'r' to reload.\n";
    }
}
