#include <iostream>

#include "Event.h"
#include "EventManager.h"
#include "User.h"
#include <sstream>

int main () {
    std::cout<<"Entering main function..."<<std::endl;
    
    EventManager::Instance();

    Event();
    User();


    return 0;
}