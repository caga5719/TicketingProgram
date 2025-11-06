#ifndef EVENT_MANAGER
#define EVENT_MANAGER

#include <map>
#include <vector>
#include <string>
#include <iostream>

#include "Event.h"
#include "User.h"
#include "Transaction.h"

class EventManager {
    private:
        static EventManager* instance_;
        std::map<std::string, Event*> events_;
        static EventManager* instance_;
        
        static int next_user_id_;
        static int next_transaction_id_;
        static int next_event_id_;

        std::map<int, Event*> events_;
        std::map<std::string, User*> users_;
        std::vector<Transaction*> transaction_history_;
        User* current_logged_in_user_;
        std::ofstream trans_log_writer_;
        const double ATTENDEE_FEE_PERCENT_;
        const double ORGANIZER_FEE_PERCENT_;



    public:
        static EventManager* Instance();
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
        std::vector<Transaction*> GetTransactionHistory() const { return transaction_history_; }
        std::vector<Transaction*> GetOrganizerTransactions(std::string organizer_id);

        void LoadUsersFromCSV(std::string filename);	
        void LoadEventsFromCSV(std::string filename);

        void CheckAndReleaseExpiredHolds();	

        void RunMainMenu();
        void RunOrganizerMenu(Organizer* org);	
        void RunAttendeeMenu(Attendee* att);

        static constexpr double ATTENDEE_FEE = .10;
        static constexpr double ORGANIZER_FEE = .10;

        ~EventManager();
        
};


#endif