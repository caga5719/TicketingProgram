#include <map>
#include <vector>
#include <string>
#include <iostream>

#include "User.h"


#include "User.h"
#include "Event.h"
#include "EventManager.h"
#include <iostream>
#include <iomanip>


//User base class
User::User(std::string user_ID, std::string password, std::string role, double starting_balance)
    : user_id_(user_ID), password_(password), role_(role), account_balance_(starting_balance) {
}

User::~User() {
}

void User::UpdateAccountBalance(double amount) {
    account_balance_ += amount;
}

void User::AddUserEvent(Event* event) {
    user_events_[event->get_event_id()] = event;
}
 

//Organzier derived classs
Organizer::Organizer(std::string user_ID, std::string password, double starting_balance)
    : User(user_ID, password, "Organizer", starting_balance) {
}

Organizer::~Organizer() {
}

void Organizer::CreateEvent(std::string type, std::string subtype, double price, std::string ticket_tier, int inventory) {
    EventManager* em = EventManager::Instance();
    Event* new_event = em->CreateEventFactory(type, subtype, price, ticket_tier, inventory, this);
    
    if (new_event) {
        AddUserEvent(new_event);
        std::cout << "Event created successfully! Event ID: " << new_event->get_event_id() <<std::endl;
    }
}

void Organizer::OpenEventSales(int event_id) {
    EventManager* em = EventManager::Instance();
    Event* event = em->GetEventByID(event_id);
    
    if (event && event->GetOrganizer() == this) {
        if (event->get_status() == "SoldOut") {
            std::cout << "Cannot reopen sales for sold out event."<<std::endl;
            return;
        }
        event->set_sales_open(true);
        std::cout << "Sales opened for Event ID: " << event_id <<std::endl;
    } else {
        std::cout << "Event not found or you don't own this event."<<std::endl;
    }
}

void Organizer::CloseEventSales(int event_id) {
    EventManager* em = EventManager::Instance();
    Event* event = em->GetEventByID(event_id);
    
    if (event && event->GetOrganizer() == this) {
        event->set_sales_open(false);
        std::cout << "Sales closed for Event ID: " << event_id <<std::endl;
    } else {
        std::cout << "Event not found or you don't own this event."<<std::endl;
    }
}

void Organizer::ViewTransactionHistory() {
    EventManager* em = EventManager::Instance();
    std::vector<Transaction*> transactions = em->GetOrganizerTransactions(user_id_);
    
    if (transactions.empty()) {
        std::cout << "No transactions found."<<std::endl;
        return;
    }
    
    std::cout << "Transaction History === "<<std::endl;
    for (Transaction* trans : transactions) {
        trans->DisplayTransaction();
    }
}

void Organizer::ViewEventSalesData(int event_id) {
    EventManager* em = EventManager::Instance();
    Event* event = em->GetEventByID(event_id);
    
    if (event && event->GetOrganizer() == this) {
        std::map<std::string, double> data = event->get_sales_data();
        std::cout << "Sales Data for Event ID: " << event_id<<std::endl;
        std::cout << "Total Sold: " << data["total_sold"] << " tickets"<<std::endl;
        std::cout << std::fixed << std::setprecision(2);
        std::cout << "Gross Revenue: $" << data["revenue"]<<std::endl;
        std::cout << "Available: " << data["available"] << " tickets"<<std::endl;
        std::cout << "Currently Held: " << data["held"] << " tickets"<<std::endl;
    } else {
        std::cout << "Event not found or you don't own this event."<<std::endl;
    }
}

void Organizer::ViewHistoricalPricing(std::string event_type) {
    EventManager* em = EventManager::Instance();
    std::cout << "\n=== Historical Pricing for " << event_type << " Events ===\n";
    std::cout << "(Feature to be fully implemented with historical data analysis)\n";
}

void Organizer::ReceivePayment(double net_amount) {
    UpdateAccountBalance(net_amount);
}

void Organizer::DisplayUserEvents() const {
    if (user_events_.empty()) {
        std::cout << "You haven't created any events yet.\n";
        return;
    }
    
    std::cout << "\n=== Your Events ===\n";
    for (const auto& pair : user_events_) {
        pair.second->DisplayEventInfo();
    }
}

void Organizer::DisplayMenu() {
    std::cout << "\n========== ORGANIZER MENU ==========\n";
    std::cout << "1. Create New Event\n";
    std::cout << "2. View My Events\n";
    std::cout << "3. Open Event Sales\n";
    std::cout << "4. Close Event Sales\n";
    std::cout << "5. View Sales Data for Event\n";
    std::cout << "6. View Transaction History\n";
    std::cout << "7. View Historical Pricing\n";
    std::cout << "8. Check Account Balance\n";
    std::cout << "9. Update Password\n";
    std::cout << "0. Logout\n";
    std::cout << "====================================\n";
}

// Attendee implementation
Attendee::Attendee(std::string user_ID, std::string password, double starting_balance)
    : User(user_ID, password, "Attendee", starting_balance) {
}

Attendee::~Attendee() {
}

bool Attendee::HoldTickets(int event_id, int quantity) {
    EventManager* em = EventManager::Instance();
    Event* event = em->GetEventByID(event_id);
    
    if (!event) {
        std::cout << "Event not found.\n";
        return false;
    }
    
    if (event->HoldTickets(this, quantity)) {
        held_tickets_timestamps_[event_id] = time(nullptr);
        return true;
    }
    
    return false;
}

bool Attendee::PurchaseHeldTickets(int event_id) {
    EventManager* em = EventManager::Instance();
    Event* event = em->GetEventByID(event_id);
    
    if (!event) {
        std::cout << "Event not found.\n";
        
        // Create failed transaction
        Transaction* trans = new Transaction(
            em->RetrieveTransactionID(),
            event_id,
            user_id_,
            "Unknown",
            0,
            0.0,
            0.0,
            0.0,
            "Fail: Event Not Found"
        );
        em->AddTransaction(trans);
        return false;
    }
    
    // Find held tickets quantity
    int quantity = event->GetHeldTicketsForAttendee(this);
    
    if (quantity == 0) {
        std::cout << "No tickets held for this event.\n";
        
        Transaction* trans = new Transaction(
            em->RetrieveTransactionID(),
            event_id,
            user_id_,
            event->GetOrganizer()->get_user_ID(),
            0,
            event->get_ticket_price(),
            0.0,
            0.0,
            "Fail: Ticket Not Held"
        );
        em->AddTransaction(trans);
        return false;
    }
    
    // Check timeout
    time_t current_time = time(nullptr);
    double elapsed = difftime(current_time, held_tickets_timestamps_[event_id]);
    
    if (elapsed >= 900) { // 15 minutes timeout
        std::cout << "Ticket hold has expired.\n";
        
        Transaction* trans = new Transaction(
            em->RetrieveTransactionID(),
            event_id,
            user_id_,
            event->GetOrganizer()->get_user_ID(),
            quantity,
            event->get_ticket_price(),
            0.0,
            0.0,
            "Fail: Timeout"
        );
        em->AddTransaction(trans);
        return false;
    }
    
    // Calculate costs
    double ticket_price = event->get_ticket_price();
    double attendee_fee = ticket_price * em->ATTENDEE_FEE;
    double organizer_fee = ticket_price * em->ORGANIZER_FEE;
    double total_cost = (ticket_price + attendee_fee) * quantity;
    
    // Check balance
    if (account_balance_ < total_cost) {
        std::cout << "Insufficient funds. Need $" << std::fixed << std::setprecision(2) 
                  << total_cost << ", have $" << account_balance_ << "\n";
        
        Transaction* trans = new Transaction(
            em->RetrieveTransactionID(),
            event_id,
            user_id_,
            event->GetOrganizer()->get_user_ID(),
            quantity,
            ticket_price,
            attendee_fee,
            organizer_fee,
            "Fail: Insufficient Funds"
        );
        em->AddTransaction(trans);
        return false;
    }
    
    // Finalize purchase
    if (event->FinalizePurchase(this, quantity)) {
        // Process payment
        UpdateAccountBalance(-total_cost);
        
        // Pay organizer
        double net_to_organizer = (ticket_price - organizer_fee) * quantity;
        event->GetOrganizer()->ReceivePayment(net_to_organizer);
        
        // Add event to user's events
        AddUserEvent(event);
        
        // Create successful transaction
        Transaction* trans = new Transaction(
            em->RetrieveTransactionID(),
            event_id,
            user_id_,
            event->GetOrganizer()->get_user_ID(),
            quantity,
            ticket_price,
            attendee_fee,
            organizer_fee,
            "Success"
        );
        em->AddTransaction(trans);
        
        std::cout << "Purchase successful! " << quantity << " ticket(s) purchased.\n";
        std::cout << "Total charged: $" << std::fixed << std::setprecision(2) << total_cost << "\n";
        
        // Remove from held timestamps
        held_tickets_timestamps_.erase(event_id);
        
        return true;
    } else {
        std::cout << "Purchase failed. Tickets may have expired or not held.\n";
        
        Transaction* trans = new Transaction(
            em->RetrieveTransactionID(),
            event_id,
            user_id_,
            event->GetOrganizer()->get_user_ID(),
            quantity,
            ticket_price,
            attendee_fee,
            organizer_fee,
            "Fail: Ticket Not Held"
        );
        em->AddTransaction(trans);
        return false;
    }
}

bool Attendee::ProcessPayment(double total_cost) {
    if (account_balance_ >= total_cost) {
        UpdateAccountBalance(-total_cost);
        return true;
    }
    return false;
}

void Attendee::ViewPurchasedTickets() {
    if (user_events_.empty()) {
        std::cout << "You haven't purchased any tickets yet.\n";
        return;
    }
    
    std::cout << "\n=== Your Purchased Tickets ===\n";
    for (const auto& pair : user_events_) {
        pair.second->DisplayEventInfo();
    }
}

void Attendee::ViewEventHistory() {
    ViewPurchasedTickets(); // For simplicity, showing all purchased tickets
}

void Attendee::DisplayUserEvents() const {
    if (user_events_.empty()) {
        std::cout << "You haven't purchased any tickets yet.\n";
        return;
    }
    
    std::cout << "\n=== Your Events ===\n";
    for (const auto& pair : user_events_) {
        pair.second->DisplayEventInfo();
    }
}

void Attendee::DisplayMenu() {
    std::cout << "\n========== ATTENDEE MENU ==========\n";
    std::cout << "1. View Available Events\n";
    std::cout << "2. Hold Tickets for Purchase\n";
    std::cout << "3. Complete Purchase (Buy Held Tickets)\n";
    std::cout << "4. View My Tickets\n";
    std::cout << "5. View Event History\n";
    std::cout << "6. Check Account Balance\n";
    std::cout << "7. Update Password\n";
    std::cout << "0. Logout\n";
    std::cout << "===================================\n";
}
