#include "EventManager.h"
#include <iostream>

int main() {
    //starts event manager instance
    EventManager* em = EventManager::Instance();

    em->RunMainMenu();
    
    return 0;
}
