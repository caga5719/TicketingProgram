#ifndef USER_H
#define USER_H

#include <string>
#include <map>
#include <ctime>

#include "Event.h"

class User {
public:
    // Constructor
    User(std::string user_ID, std::string password, std::string role, double starting_balance);
    
    // Virtual destructor
    virtual ~User();
    
    // Getters
    std::string GetUserID() const { return user_id_; }
    std::string GetPassword() const { return password_; }
    std::string GetRole() const { return role_; }
    double GetAccountBalance() const { return account_balance_; }
    
    // Setters
    void SetUserID(std::string user_ID) { user_id_ = user_ID; }
    void SetPassword(std::string password) { password_ = password; }
    
    // Account management
    virtual void UpdateAccountBalance(double amount);
    void AddUserEvent(Event* event);
    
    // Pure virtual methods
    virtual void DisplayUserEvents() const = 0;
    virtual void DisplayMenu() = 0;
    
protected:
    std::string user_id_;
    std::string password_;
    std::string role_;
    double account_balance_;
    std::map<int, Event*> user_events_;
};


class Organizer : public User {
public:

    Organizer(std::string user_ID, std::string password, double starting_balance);
    

    ~Organizer() override;
    

    void CreateEvent(std::string type, std::string subtype, double price, std::string ticket_tier, int inventory);
    void OpenEventSales(int event_id);
    void CloseEventSales(int event_id);
    void ViewTransactionHistory();
    void ViewEventSalesData(int event_id);
    void ViewHistoricalPricing(std::string event_type);
    void ReceivePayment(double net_amount);
    
    void DisplayUserEvents() const override;
    void DisplayMenu() override;
};


class Attendee : public User {
public:

    Attendee(std::string user_ID, std::string password, double starting_balance);
    

    ~Attendee() override;
    

    bool HoldTickets(int event_id, int quantity);
    bool PurchaseHeldTickets(int event_id);
    bool ProcessPayment(double total_cost);
    void ViewPurchasedTickets();
    void ViewEventHistory();
    

    void DisplayUserEvents() const override;
    void DisplayMenu() override;
    
private:
    std::map<int, time_t> held_tickets_timestamps_;
};

#endif // USER_H
