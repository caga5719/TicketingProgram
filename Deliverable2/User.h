#ifndef USER_H
#define USER_H

#include <string>
#include <map>
#include <ctime>

//using forward declarations to avoid circular references
class Event;

class User {
public:

    User(std::string user_ID, std::string password, std::string role, double starting_balance);
    virtual ~User();
    
    std::string get_user_ID() const { return user_id_; }
    std::string get_password() const { return password_; }
    std::string get_role() const { return role_; }
    double get_account_balance() const { return account_balance_; }
    

    void set_user_ID(std::string user_ID) { user_id_ = user_ID; }
    void set_password(std::string password) { password_ = password; }

    virtual void UpdateAccountBalance(double amount);
    void AddUserEvent(Event* event);
    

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

#endif
