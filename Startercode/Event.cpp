#include <map>
#include <vector>
#include <iostream>
#include <iomanip>
#include <ctime>

#include "User.h"
#include "Event.h"
#include "Transaction.h"


Event::Event(int event_id, std::string type, std::string subtype, double ticket_price, std::string ticket_tier, int starting_inventory, Organizer* organizer): 
event_id_(event_id), type_(type), subtype_(subtype), ticket_price_(ticket_price), ticket_tier_(ticket_tier), total_inventory_(starting_inventory), available_inventory_(starting_inventory), held_inventory_(0),sold_inventory_(0),sales_open_(true), organizer_(organizer){
        UpdateStatus();
};

/**
    Destructor.
*/
Event::~Event() {};

/**
    Updates the event status based on current inventory levels.
    Options are between Available, Limited, SoldOut, or Held depending on tickets left.
*/
void Event::UpdateStatus(){
    if(available_inventory_ == 0){
        status_ = "SoldOut";
    // if avaialable + held inventory is less than 10% of starting inventory
    } else if (available_inventory_ + held_inventory_ <= total_inventory_ * .1 ){
        status_ = "Limited";
    } else if (held_inventory_ > 0) {
        status_ = "Held";
    } else {
        status_ = "Available";
    }
};

/**
    Displays all the event info to the console.
    Shows the type, pricing, inventory, and sales status.
*/
void Event::DisplayEventInfo() const {
    //std::cout<<"Organzier: "<<Organizer->get_user_ID<<", ";
    std::cout<<"\nEvent ID: "<<event_id_<<", ";
    std::cout<<"Type: "<<type_<<", ";
    std::cout<<"Sub Type: "<<subtype_<<", ";
    std::cout << std::fixed << std::setprecision(2);
    std::cout<<"Ticket Price: "<<ticket_price_<<", ";
    std::cout<<"Ticket Tier: "<<ticket_tier_<<", ";
    std::cout<<"Status: "<<status_<<", ";
    std::cout<<"Total Inventory: "<<total_inventory_<<", ";
    std::cout<<"Available Inventory: "<<available_inventory_<<", ";
    std::cout<<"Held Inventory: "<<held_inventory_<<", ";
    std::cout<<"Sold Inventory: "<<sold_inventory_<<", ";
    std::cout<<"Are Sales Open: "<<std::boolalpha<<sales_open_;
};

/**
    Returns a map with sales statistics for this event.
    @return Map with keys: "total_sold", "revenue", "available", "held".
*/
std::map<std::string, double> Event::get_sales_data() const {
    std::map<std::string, double> data;

    data["total_sold"] = sold_inventory_;
    data["revenue"] = sold_inventory_ * ticket_price_;
    data["available"] = available_inventory_;
    data["held"] = held_inventory_;

    return data;
};

/**
    Checks how many tickets an attendee currently has on hold.
    @param attendee Pointer to the attendee to check.
    @return Number of tickets held by this attendee, or 0 if none.
*/
int Event::GetHeldTicketsForAttendee(Attendee* attendee) const {
    auto it = held_tickets_map_.find(attendee);
    if (it != held_tickets_map_.end()) {
        return it->second.quantity_;
    }
    return 0;
}


/**
    Puts tickets on hold for an attendee for 15 minutes (10 seconds for easy testing but can be adjusted).
    Moves tickets from available to held status and starts the timer.
    @param attendee Pointer to the attendee holding the tickets.
    @param quantity How many tickets to hold.
    @return True if successful, false if not enough tickets or sales are closed.
*/
bool Event::HoldTickets(Attendee* attendee, int quantity) {
    if (!sales_open_) {
        std::cout << "Sales are closed for this event.\n";
        return false;
    }
    
    if (quantity > available_inventory_) {
        std::cout << "Not enough tickets available.\n";
        return false;
    }
    
    // Move tickets from available to held
    available_inventory_ -= quantity;
    held_inventory_ += quantity;
    
    // Record hold with timestamp
    time_t hold_time = time(nullptr);
    held_tickets_map_[attendee] = HeldTicket(quantity, hold_time, attendee);
    
    UpdateStatus();
    std::cout << "Successfully held " << quantity << " ticket(s) for 15 minutes."<<std::endl;
    return true;
}

/**
    Checks for expired holds and releases them back to available inventory.
    Goes through all held tickets and frees up any that passed the 15 minute timeout.
    @return True if any holds were released, false if none expired.
*/
bool Event::ReleaseExpiredHolds() {
    bool released_any = false;
    time_t current_time = time(nullptr);
    
    auto it = held_tickets_map_.begin();
    while (it != held_tickets_map_.end()) {
        double elapsed = difftime(current_time, it->second.hold_start_time_);
        
        if (elapsed >= HOLD_TIMEOUT_SECONDS_) {
            // Release expired hold
            int quantity = it->second.quantity_;
            held_inventory_ -= quantity;
            available_inventory_ += quantity;
            
            std::cout << "Released " << quantity << " expired held ticket(s) for Event ID: " 
                      << event_id_ <<std::endl;
            
            it = held_tickets_map_.erase(it);
            released_any = true;
        } else {
            ++it;
        }
    }
    
    if (released_any) {
        UpdateStatus();
    }
    
    return released_any;
}

/**
    Completes the purchase of held tickets and moves them to sold status.
    Only works if the tickets are still held and haven't expired yet.
    @param attendee Pointer to the attendee purchasing.
    @param quantity Number of tickets to purchase (must match held amount).
    @return True if purchase successful, false if hold expired or doesn't exist.
*/
bool Event::FinalizePurchase(Attendee* attendee, int quantity) {
    // Check if tickets are held by this attendee
    auto it = held_tickets_map_.find(attendee);
    if (it == held_tickets_map_.end()) {
        return false;
    }
    
    if (it->second.quantity_ != quantity) {
        return false;
    }
    
    // Check if hold has expired
    time_t current_time = time(nullptr);
    double elapsed = difftime(current_time, it->second.hold_start_time_);
    if (elapsed >= HOLD_TIMEOUT_SECONDS_) {
        return false;
    }
    
    // Finalize purchase - move from held to sold
    held_inventory_ -= quantity;
    sold_inventory_ += quantity;
    
    // Remove from held tickets map
    held_tickets_map_.erase(it);
    
    UpdateStatus();
    return true;
}

Music::Music(int event_id, std::string subtype, double ticket_price, std::string ticket_tier, int starting_inventory, Organizer* organizer)
: Event(event_id, "Music", subtype, ticket_price, ticket_tier, starting_inventory, organizer) {
}

Music::~Music() {}

// Sports
Sports::Sports(int event_id, std::string subtype, double ticket_price, std::string ticket_tier, int starting_inventory, Organizer* organizer)
    : Event(event_id, "Sports", subtype, ticket_price, ticket_tier, starting_inventory, organizer) {
}

Sports::~Sports() {}

// Theatre
Theatre::Theatre(int event_id, std::string subtype, double ticket_price, std::string ticket_tier, int starting_inventory, Organizer* organizer)
    : Event(event_id, "Theatre", subtype, ticket_price, ticket_tier, starting_inventory, organizer) {
}

Theatre::~Theatre() {}

// Convention
Convention::Convention(int event_id, std::string subtype, double ticket_price, std::string ticket_tier, int starting_inventory, Organizer* organizer)
    : Event(event_id, "Convention", subtype, ticket_price, ticket_tier, starting_inventory, organizer) {
}

Convention::~Convention() {}

// Workshop
Workshop::Workshop(int event_id, std::string subtype, double ticket_price, std::string ticket_tier, int starting_inventory, Organizer* organizer)
    : Event(event_id, "Workshop", subtype, ticket_price, ticket_tier, starting_inventory, organizer) {
}

Workshop::~Workshop() {}

// SpecificEventType 

// Music subtypes
Pop::Pop(int event_id, double ticket_price, std::string ticket_tier, int starting_inventory, Organizer* organizer)
    : Music(event_id, "Pop", ticket_price, ticket_tier, starting_inventory, organizer) {
}

Pop::~Pop() {}

Rock::Rock(int event_id, double ticket_price, std::string ticket_tier, int starting_inventory, Organizer* organizer)
    : Music(event_id, "Rock", ticket_price, ticket_tier, starting_inventory, organizer) {
}

Rock::~Rock() {}

Jazz::Jazz(int event_id, double ticket_price, std::string ticket_tier, int starting_inventory, Organizer* organizer)
    : Music(event_id, "Jazz", ticket_price, ticket_tier, starting_inventory, organizer) {
}

Jazz::~Jazz() {}

//Sports subtypes
Baseball::Baseball(int event_id, double ticket_price, std::string ticket_tier, int starting_inventory, Organizer* organizer)
    : Sports(event_id, "Baseball", ticket_price, ticket_tier, starting_inventory, organizer) {
}

Baseball::~Baseball() {}

Football::Football(int event_id, double ticket_price, std::string ticket_tier, int starting_inventory, Organizer* organizer)
    : Sports(event_id, "Football", ticket_price, ticket_tier, starting_inventory, organizer) {
}

Football::~Football() {}

Basketball::Basketball(int event_id, double ticket_price, std::string ticket_tier, int starting_inventory, Organizer* organizer)
    : Sports(event_id, "Basketball", ticket_price, ticket_tier, starting_inventory, organizer) {
}

Basketball::~Basketball() {}

// Theatre
Comedy::Comedy(int event_id, double ticket_price, std::string ticket_tier, int starting_inventory, Organizer* organizer)
    : Theatre(event_id, "Comedy", ticket_price, ticket_tier, starting_inventory, organizer) {
}

Comedy::~Comedy() {}

Drama::Drama(int event_id, double ticket_price, std::string ticket_tier, int starting_inventory, Organizer* organizer)
    : Theatre(event_id, "Drama", ticket_price, ticket_tier, starting_inventory, organizer) {
}

Drama::~Drama() {}

Musical::Musical(int event_id, double ticket_price, std::string ticket_tier, int starting_inventory, Organizer* organizer)
    : Theatre(event_id, "Musical", ticket_price, ticket_tier, starting_inventory, organizer) {
}

Musical::~Musical() {}

//convention subtypes
Comics::Comics(int event_id, double ticket_price, std::string ticket_tier, int starting_inventory, Organizer* organizer)
    : Convention(event_id, "Comics", ticket_price, ticket_tier, starting_inventory, organizer) {
}

Comics::~Comics() {}

Coins::Coins(int event_id, double ticket_price, std::string ticket_tier, int starting_inventory, Organizer* organizer)
    : Convention(event_id, "Coins", ticket_price, ticket_tier, starting_inventory, organizer) {
}

Coins::~Coins() {}

Technology::Technology(int event_id, double ticket_price, std::string ticket_tier, int starting_inventory, Organizer* organizer)
    : Convention(event_id, "Technology", ticket_price, ticket_tier, starting_inventory, organizer) {
}

Technology::~Technology() {}

// Workshop subtypes
Cars::Cars(int event_id, double ticket_price, std::string ticket_tier, int starting_inventory, Organizer* organizer)
    : Workshop(event_id, "Cars", ticket_price, ticket_tier, starting_inventory, organizer) {
}

Cars::~Cars() {}

Airplanes::Airplanes(int event_id, double ticket_price, std::string ticket_tier, int starting_inventory, Organizer* organizer)
    : Workshop(event_id, "Airplanes", ticket_price, ticket_tier, starting_inventory, organizer) {
}

Airplanes::~Airplanes() {}

Photography::Photography(int event_id, double ticket_price, std::string ticket_tier, int starting_inventory, Organizer* organizer)
    : Workshop(event_id, "Photography", ticket_price, ticket_tier, starting_inventory, organizer) {
}

Photography::~Photography() {}