#include <map>
#include <vector>
#include <string>
#include <iostream>

#include "EventManager.h"

EventManager* EventManager::instance_ = nullptr;

EventManager::EventManager(){
};
 
EventManager* EventManager::Instance(){
    if(instance_ == nullptr){
        instance_ = new EventManager;
    }
    return instance_;
};