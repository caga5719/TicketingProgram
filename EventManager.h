#ifndef EVENT_MANAGER
#define EVENT_MANAGER

#include <map>
#include <vector>
#include <string>
#include <iostream>

//using forward declarations to avoid circular references
class Transaction;
class Event;
class User;
class Organizer;
class Attendee;


class EventManager {
    private:
        EventManager();
        
        static EventManager* instance_;
        
        static int next_user_id_;
        static int next_transaction_id_;
        static int next_event_id_;

        std::map<int, Event*> events_;
        std::map<std::string, User*> users_;
        std::vector<Transaction*> transaction_history_;

        User* current_logged_in_user_;
        
        time_t last_hold_check_time_;

        void ClearTerminal();
        void WaitForEnter();
        void AutoCheckExpiredHolds();


    public:
        static EventManager* Instance();

        EventManager(const EventManager&) = delete;
        EventManager& operator=(const EventManager&) = delete;

        static int RetrieveUserID();
        static int RetrieveTransactionID();	
        static int RetrieveEventID();	

        void AddUser(std::string user_ID, std::string password, std::string role, double starting_balance);
        User* LoginUser(std::string user_ID, std::string password);	

        void DisplayAllEvents();	
        void DisplayAvailableEvents();	

        Event* CreateEventFactory(std::string type, std::string subtype, double price, std::string ticket_tier, int inventory, Organizer* organizer);
        Event* GetEventByID(int event_id);

        void AddTransaction(Transaction* trans);	
        void LogTransactionToCSV(Transaction* trans);
        std::vector<Transaction*> get_transaction_history() const { return transaction_history_; }
        std::vector<Transaction*> GetOrganizerTransactions(std::string organizer_id);

        void LoadUsersFromCSV(std::string filename);	
        void LoadEventsFromCSV(std::string filename);

        void CheckAndReleaseExpiredHolds();	

        void RunMainMenu();
        void RunOrganizerMenu(Organizer* org);	
        void RunAttendeeMenu(Attendee* att);

        static constexpr double ATTENDEE_FEE = .10;
        static constexpr double ORGANIZER_FEE = .15;

        ~EventManager();
        
};


#endif