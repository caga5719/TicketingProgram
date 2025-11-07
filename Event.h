#ifndef EVENT_H
#define EVENT_H

#include <string>
#include <map>


//using forward declarations to avoid circular references
class User;
struct HeldTicket;

class Event {
public:
    Event(int event_id, std::string type, std::string subtype, double ticket_price,
          std::string ticket_tier, int starting_inventory, Organizer* organizer);
          
    virtual ~Event();
    
    int get_event_id() const { return event_id_; }
    double get_ticket_price() const { return ticket_price_; }
    std::string get_type() const { return type_; }
    std::string get_subtype() const { return subtype_; }
    std::string get_ticket_tier() const { return ticket_tier_; }
    std::string get_status() const { return status_; }
    int get_available_inventory() const { return available_inventory_; }
    int get_total_inventory() const { return total_inventory_; }
    int get_held_inventory() const { return held_inventory_; }
    int get_sold_inventory() const { return sold_inventory_; }
    std::map<std::string, double> get_sales_data() const;


    bool IsSalesOpen() const { return sales_open_; }
    Organizer* GetOrganizer() const { return organizer_; }
    
    int GetHeldTicketsForAttendee(Attendee* attendee) const;
    
    void set_ticket_price(double price) { ticket_price_ = price; }
    void set_ticket_tier(std::string tier) { ticket_tier_ = tier; }
    void set_sales_open(bool open) { sales_open_ = open; }
    
    void UpdateStatus();
    
    bool HoldTickets(Attendee* attendee, int quantity);
    bool ReleaseExpiredHolds();
    bool FinalizePurchase(Attendee* attendee, int quantity);
    
    void DisplayEventInfo() const;
    
    
protected:
    int event_id_;
    std::string type_;
    std::string subtype_;
    double ticket_price_;
    std::string ticket_tier_;
    std::string status_;
    int total_inventory_;
    int available_inventory_;
    int held_inventory_;
    int sold_inventory_;
    bool sales_open_;
    Organizer* organizer_;
    std::map<Attendee*, HeldTicket> held_tickets_map_;
    static const int HOLD_TIMEOUT_SECONDS_ = 900; 
};


class Music : public Event {
public:
    Music(int event_id, std::string subtype, double ticket_price, std::string ticket_tier, int starting_inventory, Organizer* organizer);
    virtual ~Music();
};

class Sports : public Event {
public:
    Sports(int event_id, std::string subtype, double ticket_price, std::string ticket_tier, int starting_inventory, Organizer* organizer);
    virtual ~Sports();
};

class Theatre : public Event {
public:
    Theatre(int event_id, std::string subtype, double ticket_price, std::string ticket_tier, int starting_inventory, Organizer* organizer);
    virtual ~Theatre();
};

class Convention : public Event {
public:
    Convention(int event_id, std::string subtype, double ticket_price, std::string ticket_tier, int starting_inventory, Organizer* organizer);
    virtual ~Convention();
};

class Workshop : public Event {
public:
    Workshop(int event_id, std::string subtype, double ticket_price, std::string ticket_tier, int starting_inventory, Organizer* organizer);
    virtual ~Workshop();
};

class Pop : public Music {
public:
    Pop(int event_id, double ticket_price, std::string ticket_tier, int starting_inventory, Organizer* organizer);
    ~Pop() override;
};

class Rock : public Music {
public:
    Rock(int event_id, double ticket_price, std::string ticket_tier, int starting_inventory, Organizer* organizer);
    ~Rock() override;
};

class Jazz : public Music {
public:
    Jazz(int event_id, double ticket_price, std::string ticket_tier, int starting_inventory, Organizer* organizer);
    ~Jazz() override;
};

// Sports subtypes
class Baseball : public Sports {
public:
    Baseball(int event_id, double ticket_price, std::string ticket_tier, int starting_inventory, Organizer* organizer);
    ~Baseball() override;
};

class Football : public Sports {
public:
    Football(int event_id, double ticket_price, std::string ticket_tier, int starting_inventory, Organizer* organizer);
    ~Football() override;
};

class Basketball : public Sports {
public:
    Basketball(int event_id, double ticket_price, std::string ticket_tier, int starting_inventory, Organizer* organizer);
    ~Basketball() override;
};

class Comedy : public Theatre {
public:
    Comedy(int event_id, double ticket_price, std::string ticket_tier, int starting_inventory, Organizer* organizer);
    ~Comedy() override;
};

class Drama : public Theatre {
public:
    Drama(int event_id, double ticket_price, std::string ticket_tier, int starting_inventory, Organizer* organizer);
    ~Drama() override;
};

class Musical : public Theatre {
public:
    Musical(int event_id, double ticket_price, std::string ticket_tier, int starting_inventory, Organizer* organizer);
    ~Musical() override;
};

class Comics : public Convention {
public:
    Comics(int event_id, double ticket_price, std::string ticket_tier, int starting_inventory, Organizer* organizer);
    ~Comics() override;
};

class Coins : public Convention {
public:
    Coins(int event_id, double ticket_price, std::string ticket_tier, int starting_inventory, Organizer* organizer);
    ~Coins() override;
};

class Technology : public Convention {
public:
    Technology(int event_id, double ticket_price, std::string ticket_tier, int starting_inventory, Organizer* organizer);
    ~Technology() override;
};

class Cars : public Workshop {
public:
    Cars(int event_id, double ticket_price, std::string ticket_tier, int starting_inventory, Organizer* organizer);
    ~Cars() override;
};

class Airplanes : public Workshop {
public:
    Airplanes(int event_id, double ticket_price, std::string ticket_tier, int starting_inventory, Organizer* organizer);
    ~Airplanes() override;
};

class Photography : public Workshop {
public:
    Photography(int event_id, double ticket_price, std::string ticket_tier, int starting_inventory, Organizer* organizer);
    ~Photography() override;
};

#endif 
