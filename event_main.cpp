#include <iostream>

#include "Event.h"

#include <sstream>

int main () {
    int event_id = 1;
    double ticket_price = 55.55;
    std::string ticket_tier = "Economy";
    int starting_inventory = 100;
    Organizer* organizer = new Organizer();
    Comedy test(event_id, ticket_price, ticket_tier, starting_inventory, organizer);

    return 0;
}