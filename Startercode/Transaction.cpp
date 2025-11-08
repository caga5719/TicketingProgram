#include "Transaction.h"
#include <iostream>
#include <iomanip>

/**
    Creates a new transaction record for a ticket purchase.
    This sets up all the transaction details and does fee calculations.
    @param trans_id Unique ID for this transaction.
    @param event_id Which event this is for.
    @param attendee_id Who's buying the tickets.
    @param organizer_id Who's selling the tickets.
    @param quantity How many tickets.
    @param ticket_price Price per ticket.
    @param attendee_fee Extra fee the attendee pays.
    @param organizer_fee Amount taken from organizer.
    @param status Whether it worked or failed.
*/
Transaction::Transaction(int trans_id, int event_id, std::string attendee_id, std::string organizer_id, int quantity, double ticket_price, double attendee_fee, double organizer_fee, std::string status)
    : transaction_id_(trans_id), event_id_(event_id), attendee_id_(attendee_id),
      organizer_id_(organizer_id), quantity_(quantity), ticket_price_(ticket_price),
      attendee_fee_(attendee_fee), organizer_fee_(organizer_fee), status_(status) {
    
    // Calculate totals revenue and profit for organzier
    total_charged_ = (ticket_price_ * quantity_) + (attendee_fee_ * quantity_);
    net_to_organizer_ = (ticket_price_ * quantity_) - (organizer_fee_ * quantity_);
    
    // Set times tamp to current time
    timestamp_ = time(nullptr);
}

/**
    Prints out all the transaction info to the console.
    Shows who bought what, how much paid, and when it happened.
*/
void Transaction::DisplayTransaction() const {
    std::cout << "                   "<<std::endl;
    std::cout << "Transaction ID: " << transaction_id_ << std::endl;
    std::cout << "Event ID: " << event_id_ << std::endl;
    std::cout << "Attendee: " << attendee_id_ << std::endl;
    std::cout << "Organizer: " << organizer_id_ << std::endl;
    std::cout << "Quantity: " << quantity_ << " ticket(s)"<< std::endl;
    std::cout << std::fixed << std::setprecision(2);
    std::cout << "Ticket Price: $" << ticket_price_ << " each "<<std::endl;
    std::cout << "Attendee Fee: $" << attendee_fee_ << " per ticket"<<std::endl;
    std::cout << "Total Charged to Attendee: $" << total_charged_<< std::endl;
    std::cout << "Net to Organizer: $" << net_to_organizer_ << std::endl;
    std::cout << "Status: " << status_ << std::endl;
    std::cout << "                   "<<std::endl;
    
    char time_str[26];
    ctime_r(&timestamp_, time_str);
    std::cout << "Timestamp: " << time_str;
    std::cout << "                      "<<std::endl;
}
