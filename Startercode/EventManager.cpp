#include "EventManager.h"
#include "User.h"
#include "Event.h"
#include "Transaction.h"

#include <iostream>
#include <fstream>
#include <sstream>
#include <iomanip>
#include <algorithm>

EventManager* EventManager::instance_ = nullptr;
int EventManager::next_user_id_ = 1000;
int EventManager::next_transaction_id_ = 1;
int EventManager::next_event_id_ = 1;

/**
    Private constructor for EventManager singleton that loads users from CSV.
*/
EventManager::EventManager() : current_logged_in_user_(nullptr) {
    LoadUsersFromCSV("users.csv");
    LoadEventsFromCSV("event_history.csv");
}


/**
    Destructor 
*/
EventManager::~EventManager() {
    for (auto& pair : users_) {
        delete pair.second;
    }
    
    for (auto& pair : events_) {
        delete pair.second;
    }
    
    for (Transaction* trans : transaction_history_) {
        delete trans;
    }
}

/**
    Gets the singleton instance of EventManager.
    Creates it if it doesn't exist yet.
    @return Pointer to the single EventManager instance.
*/
EventManager* EventManager::Instance() {
    if (instance_ == nullptr) {
        instance_ = new EventManager();
    }
    return instance_;
}

/**
    Returns the next available user ID and increments the counter.
    @return Next unique user ID.
*/
int EventManager::RetrieveUserID() {
    return next_user_id_++;
}

/**
    Returns the next available transaction ID and increments the counter.
    @return Next unique transaction ID.
*/
int EventManager::RetrieveTransactionID() {
    return next_transaction_id_++;
}

/**
    Returns the next available event ID and increments the counter.
    @return Next unique event ID.
*/
int EventManager::RetrieveEventID() {
    return next_event_id_++;
}

/**
    Creates a new user account and adds it to the system.
    Checks for duplicate IDs and validates the role.
    @param user_ID Username for login.
    @param password User's password.
    @param role Either "Organizer" or "Attendee".
    @param starting_balance How much money they start with.
*/
void EventManager::AddUser(std::string user_ID, std::string password, std::string role, double starting_balance) {
    if (users_.find(user_ID) != users_.end()) {
        std::cout << "User ID already exists. Please choose a different ID.\n";
        return;
    }
    
    User* new_user = nullptr;
    
    if (role == "Organizer") {
        new_user = new Organizer(user_ID, password, starting_balance);
    } else if (role == "Attendee") {
        new_user = new Attendee(user_ID, password, starting_balance);
    } else {
        std::cout << "Invalid role."<<std::endl;
        return;
    }
    
    users_[user_ID] = new_user;
    std::cout << "User created successfully!"<<std::endl;
}

/**
    Logs in a user by checking their credentials.
    @param user_ID Username to login with.
    @param password Password to check.
    @return Pointer to the logged in user, or nullptr if login failed.
*/
User* EventManager::LoginUser(std::string user_ID, std::string password) {
    auto it = users_.find(user_ID);
    
    if (it == users_.end()) {
        std::cout << "User not found."<<std::endl;
        return nullptr;
    }
    
    if (it->second->get_password() != password) {
        std::cout << "Incorrect password."<<std::endl;
        return nullptr;
    }
    
    current_logged_in_user_ = it->second;
    std::cout << "\nLogin successful! Welcome, " << user_ID <<std::endl;
    return it->second;
}


/**
    Displays all events in the system to the console.
*/
void EventManager::DisplayAllEvents() {
    if (events_.empty()) {
        std::cout << "No events available."<<std::endl;
        return;
    }
    
    std::cout << "\nAll Events"<<std::endl;
    for (const auto& pair : events_) {
        pair.second->DisplayEventInfo();
    }
}

/**
    Displays only events that are currently available for purchase.
    Checks for expired holds first, then shows events with open sales and tickets.
*/
void EventManager::DisplayAvailableEvents() {
    AutoCheckExpiredHolds();

    bool found = false;
    
    std::cout << "\nAvailable Events"<<std::endl;
    for (const auto& pair : events_) {
        Event* event = pair.second;
        if (event->IsSalesOpen() && event->get_available_inventory() > 0) {
            event->DisplayEventInfo();
            found = true;
        }
    }
    
    if (!found) {
        std::cout << "No available events at this time."<<std::endl;
    }
}

/**
    Factory method that creates the right type of event based on type and subtype.
    Supports all 15 event combinations (5 types x 3 subtypes each).
    @param type Main category (Music, Sports, Theatre, Convention, Workshop).
    @param subtype Specific type (Pop, Baseball, Comedy, etc.).
    @param price Ticket price.
    @param ticket_tier Ticket tier (VIP, Standard, Economy).
    @param inventory Number of tickets available.
    @param organizer Who's creating this event.
    @return Pointer to the newly created event, or nullptr if invalid type/subtype.
*/
Event* EventManager::CreateEventFactory(std::string type, std::string subtype, double price,std::string ticket_tier, int inventory, Organizer* organizer) {
    int event_id = RetrieveEventID();
    Event* new_event = nullptr;
    
    if (type == "Music") {
        if (subtype == "Pop") {
            new_event = new Pop(event_id, price, ticket_tier, inventory, organizer);
        } else if (subtype == "Rock") {
            new_event = new Rock(event_id, price, ticket_tier, inventory, organizer);
        } else if (subtype == "Jazz") {
            new_event = new Jazz(event_id, price, ticket_tier, inventory, organizer);
        }
    } else if (type == "Sports") {
        if (subtype == "Baseball") {
            new_event = new Baseball(event_id, price, ticket_tier, inventory, organizer);
        } else if (subtype == "Football") {
            new_event = new Football(event_id, price, ticket_tier, inventory, organizer);
        } else if (subtype == "Basketball") {
            new_event = new Basketball(event_id, price, ticket_tier, inventory, organizer);
        }
    } else if (type == "Theatre") {
        if (subtype == "Comedy") {
            new_event = new Comedy(event_id, price, ticket_tier, inventory, organizer);
        } else if (subtype == "Drama") {
            new_event = new Drama(event_id, price, ticket_tier, inventory, organizer);
        } else if (subtype == "Musical") {
            new_event = new Musical(event_id, price, ticket_tier, inventory, organizer);
        }
    } else if (type == "Convention") {
        if (subtype == "Comics") {
            new_event = new Comics(event_id, price, ticket_tier, inventory, organizer);
        } else if (subtype == "Coins") {
            new_event = new Coins(event_id, price, ticket_tier, inventory, organizer);
        } else if (subtype == "Technology") {
            new_event = new Technology(event_id, price, ticket_tier, inventory, organizer);
        }
    } else if (type == "Workshop") {
        if (subtype == "Cars") {
            new_event = new Cars(event_id, price, ticket_tier, inventory, organizer);
        } else if (subtype == "Airplanes") {
            new_event = new Airplanes(event_id, price, ticket_tier, inventory, organizer);
        } else if (subtype == "Photography") {
            new_event = new Photography(event_id, price, ticket_tier, inventory, organizer);
        }
    }
    
    if (new_event) {
        events_[event_id] = new_event;
    } else {
        std::cout << "Invalid event type or subtype."<<std::endl;
    }
    
    return new_event;
}


/**
    Looks up an event by its ID number.
    @param event_id The ID to search for.
    @return Pointer to the event if found, nullptr otherwise.
*/
Event* EventManager::GetEventByID(int event_id) {
    auto it = events_.find(event_id);
    if (it != events_.end()) {
        return it->second;
    }
    return nullptr;
}


/**
    Adds a transaction to the history and logs it to CSV.
    @param trans Pointer to the transaction to add.
*/
void EventManager::AddTransaction(Transaction* trans) {
    transaction_history_.push_back(trans);
    LogTransactionToCSV(trans);
}

/**
    Writes a transaction to the transactions.csv file.
    @param trans Transaction to log.
*/
void EventManager::LogTransactionToCSV(Transaction* trans) {
    std::ofstream outfile("transactions.csv", std::ios::app);
    
    if (outfile.is_open()) {
        outfile << trans->get_transaction_id() << ","
                << trans->get_event_id() << ","
                << trans->get_attendee_id() << ","
                << trans->get_organizer_id() << ","
                << trans->get_quantity() << ","
                << trans->get_ticket_price() << ","
                << trans->get_attendee_fee() << ","
                << trans->get_organizer_fee() << ","
                << trans->get_total_charged() << ","
                << trans->get_net_to_organizer() << ","
                << trans->get_status() << ","
                << trans->get_timestamp() <<std::endl;
        outfile.close();
    }
}

/**
    Gets all transactions for a specific organizer.
    @param organizer_id The organizer's user ID.
    @return Vector of transaction pointers for that organizer.
*/
std::vector<Transaction*> EventManager::GetOrganizerTransactions(std::string organizer_id) {
    std::vector<Transaction*> result;
    
    for (Transaction* trans : transaction_history_) {
        if (trans->get_organizer_id() == organizer_id) {
            result.push_back(trans);
        }
    }
    
    return result;
}

/**
    Checks all events for expired ticket holds and releases them.
    Makes tickets available again if the 15 minute timer ran out.
*/
void EventManager::CheckAndReleaseExpiredHolds() {
    for (auto& pair : events_) {
        pair.second->ReleaseExpiredHolds();
    }
}

/**
    Automatically checks for expired holds every 30 seconds.
    Prevents constant checking while still being responsive.
*/
void EventManager::AutoCheckExpiredHolds() {
    time_t current_time = time(nullptr);
    
    //30 seconds to avoid too much checking
    if (difftime(current_time, last_hold_check_time_) >= 30.0) {
        CheckAndReleaseExpiredHolds();
        last_hold_check_time_ = current_time;
    }
}


/**
    Loads user data from a CSV file.
    Skips the header line and creates users for each row.
    @param filename Path to the CSV file.
*/
void EventManager::LoadUsersFromCSV(std::string filename) {
    std::ifstream infile(filename);
    
    if (!infile.is_open()) {
        std::cout << "Could not open " << filename << ". Starting with empty user database."<<std::endl;
        return;
    }
    
    std::string line;
    std::getline(infile, line); // Skip header
    
    while (std::getline(infile, line)) {
        std::stringstream ss(line);
        std::string user_id, password, role, balance_str;
        
        std::getline(ss, user_id, ',');
        std::getline(ss, password, ',');
        std::getline(ss, role, ',');
        std::getline(ss, balance_str, ',');
        
        double balance = std::stod(balance_str);
        
        AddUser(user_id, password, role, balance);
    }
    
    infile.close();
    std::cout << "Loaded users from " << filename <<std::endl;
}


/**
    Loads event history from a CSV file.
    Creates events for organizers that exist in the system.
    @param filename Path to the CSV file.
*/
void EventManager::LoadEventsFromCSV(std::string filename) {
    std::ifstream infile(filename);
    
    if (!infile.is_open()) {
        std::cout << "Could not open " << filename << ". Starting with empty event database."<<std::endl;
        return;
    }
    
    std::string line;
    std::getline(infile, line);
    
    while (std::getline(infile, line)) {
        std::stringstream ss(line);
        std::string event_id_str, type, subtype, price_str, tier, inventory_str, organizer_id;
        
        std::getline(ss, event_id_str, ',');
        std::getline(ss, type, ',');
        std::getline(ss, subtype, ',');
        std::getline(ss, price_str, ',');
        std::getline(ss, tier, ',');
        std::getline(ss, inventory_str, ',');
        std::getline(ss, organizer_id, ',');
        
        auto it = users_.find(organizer_id);
        if (it != users_.end() && it->second->get_role() == "Organizer") {
            Organizer* org = dynamic_cast<Organizer*>(it->second);
            if (org) {
                double price = std::stod(price_str);
                int inventory = std::stoi(inventory_str);
                
                CreateEventFactory(type, subtype, price, tier, inventory, org);
            }
        }
    }
    
    infile.close();
    std::cout << "Loaded events from " << filename <<std::endl;
}


/**
    Clears the terminal by printing newlines.
*/
void EventManager::ClearTerminal() {
    std::cout << "\n\n\n\n\n";
}

/**
    Pauses and waits for user to press Enter before continuing.
*/
void EventManager::WaitForEnter() {
    std::cout << "\nPress Enter to continue...";
    std::cin.get();
}

/**
    Main program loop - shows the main menu and handles user choice.
    Lets users login, create accounts, or view events.
*/
void EventManager::RunMainMenu() {
    bool running = true;
    
    std::cout << "    "<<std::endl;
    std::cout << "  Welcome to EventPass Ticket Manager!"<<std::endl;
    std::cout << "\n"<<std::endl;
    
    while (running) {
        AutoCheckExpiredHolds();

        std::cout << "\nMAIN MENU"<<std::endl;
        std::cout << "1. Login as Organizer"<<std::endl;
        std::cout << "2. Login as Attendee"<<std::endl;
        std::cout << "3. Create Organizer Account"<<std::endl;
        std::cout << "4. Create Attendee Account"<<std::endl;
        std::cout << "5. View All Events"<<std::endl;
        std::cout << "0. Exit"<<std::endl;
        std::cout << "       "<<std::endl;
        std::cout << "Enter choice: "<<std::endl;
        
        int choice;
        std::cin >> choice;
        std::cin.ignore();
        
        if (choice == 0) {
            running = false;
            std::cout << "\nThank you for using EventPass! Goodbye."<<std::endl;
            break;
        }
        
        if (choice == 1 || choice == 2) {
            std::string user_id, password;
            std::cout << "Enter User ID: ";
            std::getline(std::cin, user_id);
            std::cout << "Enter Password: ";
            std::getline(std::cin, password);
            
            User* user = LoginUser(user_id, password);
            
            if (user) {
                if (user->get_role() == "Organizer") {
                    Organizer* org = dynamic_cast<Organizer*>(user);
                    if (org) RunOrganizerMenu(org);
                } else if (user->get_role() == "Attendee") {
                    Attendee* att = dynamic_cast<Attendee*>(user);
                    if (att) RunAttendeeMenu(att);
                }
                
                CheckAndReleaseExpiredHolds();
            }
        } else if (choice == 3 || choice == 4) {
            std::string user_id, password;
            double balance;
            std::string role = (choice == 3) ? "Organizer" : "Attendee";
            
            std::cout << "Enter User ID: ";
            std::getline(std::cin, user_id);
            std::cout << "Enter Password: ";
            std::getline(std::cin, password);
            std::cout << "Enter Starting Balance: $";
            std::cin >> balance;
            std::cin.ignore();
            
            AddUser(user_id, password, role, balance);
            
            User* user = LoginUser(user_id, password);
            if (user) {
                if (role == "Organizer") {
                    Organizer* org = dynamic_cast<Organizer*>(user);
                    if (org) RunOrganizerMenu(org);
                } else {
                    Attendee* att = dynamic_cast<Attendee*>(user);
                    if (att) RunAttendeeMenu(att);
                }
            }
        } else if (choice == 5) {
            DisplayAllEvents();
            WaitForEnter();
        } else {
            std::cout << "Invalid choice. Please try again."<<std::endl;
        }
    }
}

/**
    Runs the organizer menu loop.
    Shows options for creating events, viewing sales data, managing events, etc.
    @param org Pointer to the logged in organizer.
*/
void EventManager::RunOrganizerMenu(Organizer* org) {
    bool logged_in = true;
    
    while (logged_in) {
        AutoCheckExpiredHolds();

        org->DisplayMenu();
        std::cout << "Enter choice: ";
        
        int choice;
        std::cin >> choice;
        std::cin.ignore();
        
        switch (choice) {
            case 1: { // Create event
                std::string type, subtype, tier;
                double price;
                int inventory;
                
                std::cout << "\nEvent Types: Music, Sports, Theatre, Convention, Workshop"<<std::endl;
                std::cout << "Enter event type: ";
                std::getline(std::cin, type);
                
                std::cout << "\nSubtypes:"<<std::endl;
                std::cout << "Music: Pop, Rock, Jazz"<<std::endl;
                std::cout << "Sports: Baseball, Football, Basketball"<<std::endl;
                std::cout << "Theatre: Comedy, Drama, Musical"<<std::endl;
                std::cout << "Convention: Comics, Coins, Technology"<<std::endl;
                std::cout << "Workshop: Cars, Airplanes, Photography"<<std::endl;
                std::cout << "Enter subtype: ";
                std::getline(std::cin, subtype);
                
                std::cout << "Enter ticket tier (VIP/Standard/Economy): ";
                std::getline(std::cin, tier);
                
                std::cout << "Enter ticket price: $";
                std::cin >> price;
                
                std::cout << "Enter ticket inventory: ";
                std::cin >> inventory;
                std::cin.ignore();
                
                org->CreateEvent(type, subtype, price, tier, inventory);
                WaitForEnter();
                break;
            }
            case 2: 
                org->DisplayUserEvents();
                WaitForEnter();
                break;
            case 3: { 
                int event_id;
                std::cout << "Enter Event ID: ";
                std::cin >> event_id;
                std::cin.ignore();
                org->OpenEventSales(event_id);
                WaitForEnter();
                break;
            }
            case 4: {
                int event_id;
                std::cout << "Enter Event ID: ";
                std::cin >> event_id;
                std::cin.ignore();
                org->CloseEventSales(event_id);
                WaitForEnter();
                break;
            }
            case 5: { 
                int event_id;
                std::cout << "Enter Event ID: ";
                std::cin >> event_id;
                std::cin.ignore();
                org->ViewEventSalesData(event_id);
                WaitForEnter();
                break;
            }
            case 6: 
                org->ViewTransactionHistory();
                WaitForEnter();
                break;
            case 7: { 
                std::string type;
                std::cout << "Enter event type: ";
                std::getline(std::cin, type);
                org->ViewHistoricalPricing(type);
                WaitForEnter();
                break;
            }
            case 8:
                std::cout << "Account Balance: $" << std::fixed << std::setprecision(2) 
                          << org->get_account_balance() <<std::endl;
                WaitForEnter();
                break;
            case 9: {
                std::string new_password;
                std::cout << "Enter new password: ";
                std::getline(std::cin, new_password);
                org->set_password(new_password);
                std::cout << "Password updated successfully."<<std::endl;
                WaitForEnter();
                break;
            }
            case 0: 
                logged_in = false;
                std::cout << "Logging out..."<<std::endl;
                break;
            default:
                std::cout << "Invalid choice. Please try again."<<std::endl;
                WaitForEnter();
        }
    }
}

/**
    Runs the attendee menu loop.
    Shows options for viewing events, holding tickets, and making purchases.
    @param att Pointer to the logged in attendee.
*/
void EventManager::RunAttendeeMenu(Attendee* att) {
    bool logged_in = true;
    
    while (logged_in) {
        AutoCheckExpiredHolds();
        att->DisplayMenu();
        std::cout << "Enter choice: ";
        
        int choice;
        std::cin >> choice;
        std::cin.ignore();
        
        switch (choice) {
            case 1: 
                DisplayAvailableEvents();
                WaitForEnter();
                break;
            case 2: { 
                int event_id, quantity;
                std::cout << "Enter Event ID: ";
                std::cin >> event_id;
                std::cout << "Enter quantity: ";
                std::cin >> quantity;
                std::cin.ignore();
                
                att->HoldTickets(event_id, quantity);
                WaitForEnter();
                break;
            }
            case 3: { 
                int event_id;
                std::cout << "Enter Event ID: ";
                std::cin >> event_id;
                std::cin.ignore();
                
                att->PurchaseHeldTickets(event_id);
                WaitForEnter();
                break;
            }
            case 4: 
                att->ViewPurchasedTickets();
                WaitForEnter();
                break;
            case 5: 
                att->ViewEventHistory();
                WaitForEnter();
                break;
            case 6: 
                std::cout << "Account Balance: $" << std::fixed << std::setprecision(2) 
                          << att->get_account_balance() <<std::endl;
                WaitForEnter();
                break;
            case 7: { 
                std::string new_password;
                std::cout << "Enter new password: ";
                std::getline(std::cin, new_password);
                att->set_password(new_password);
                std::cout << "Password updated successfully."<<std::endl;
                WaitForEnter();
                break;
            }
            case 0: 
                logged_in = false;
                std::cout << "Logging out..."<<std::endl;
                break;
            default:
                std::cout << "Invalid choice. Please try again."<<std::endl;
                WaitForEnter();
        }
    }
}
