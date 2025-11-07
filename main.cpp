#include "EventManager.h"
#include <iostream>

int main() {
    // Get EventManager singleton instance
    // This automatically loads CSV data in the constructor
    EventManager* em = EventManager::Instance();
    
    // Run the main menu
    em->RunMainMenu();
    
    return 0;
}
