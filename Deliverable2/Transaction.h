#ifndef TRANSACTION_H
#define TRANSACTION_H

#include <string>
#include <ctime>

//Using forward declaration to avoid circular references
class Attendee;

struct HeldTicket {
    int quantity_;
    time_t hold_start_time_;
    Attendee* attendee_;
    
    HeldTicket() : quantity_(0), hold_start_time_(0), attendee_(nullptr) {}
    HeldTicket(int quantity, time_t start_time, Attendee* attendee): quantity_(quantity), hold_start_time_(start_time), attendee_(attendee) {}
};

class Transaction {
public:
    Transaction(int trans_id, int event_id, std::string attendee_id, std::string organizer_id, int quantity, double ticket_price, double attendee_fee, double organizer_fee, std::string status);
    
    int get_transaction_id() const { return transaction_id_; }
    int get_event_id() const { return event_id_; }
    std::string get_attendee_id() const { return attendee_id_; }
    std::string get_organizer_id() const { return organizer_id_; }
    int get_quantity() const { return quantity_; }
    double get_ticket_price() const { return ticket_price_; }
    double get_attendee_fee() const { return attendee_fee_; }
    double get_organizer_fee() const { return organizer_fee_; }
    double get_total_charged() const { return total_charged_; }
    double get_net_to_organizer() const { return net_to_organizer_; }
    std::string get_status() const { return status_; }
    time_t get_timestamp() const { return timestamp_; }

    void DisplayTransaction() const;
    
    std::string GetStatusString() const { return status_; }
    
private:
    int transaction_id_;
    int event_id_;
    std::string attendee_id_;
    std::string organizer_id_;
    int quantity_;
    double ticket_price_;
    double attendee_fee_;
    double organizer_fee_;
    double total_charged_;
    double net_to_organizer_;
    std::string status_;
    time_t timestamp_;
};

#endif
