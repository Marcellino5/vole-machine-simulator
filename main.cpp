#include "include/UserInterfaceManager.h"
#include <iostream>
using namespace std;

int main()
{
    VoleMachine machine;
    UserInterfaceManager manager(machine);
    manager.run();
    return 0;
}
