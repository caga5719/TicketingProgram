#include "EventManager.h"
#include <iostream>
#include <fstream>
#include <sstream>
#include <iomanip>
#include <algorithm>

// Initialize static members
EventManager* EventManager::instance_ = nullptr;
int EventManager::next_user_id_ = 1000;
int EventManager::next_transaction_id_ = 1;
int EventManager::next_event_id_ = 1;

// Private constructor
EventManager::EventManager() : current_logged_in_user_(nullptr) {
    // Load initial data from CSV files
    LoadUsersFromCSV("users.csv");
    LoadEventsFromCSV("event_history.csv");
}

// Destructor
EventManager::~EventManager() {
    // Clean up dynamically allocated memory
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

// Singleton accessor
EventManager* EventManager::Instance() {
    if (instance_ == nullptr) {
        instance_ = new EventManager();
    }
    return instance_;
}

// Static ID generators
int EventManager::RetrieveUserID() {
    return next_user_id_++;
}

int EventManager::RetrieveTransactionID() {
    return next_transaction_id_++;
}

int EventManager::RetrieveEventID() {
    return next_event_id_++;
}

// User management
void EventManager::AddUser(std::string user_ID, std::string password, std::string role, double starting_balance) {
    // Check if user already exists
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
        std::cout << "Invalid role.\n";
        return;
    }
    
    users_[user_ID] = new_user;
    std::cout << "User created successfully!\n";
}

User* EventManager::LoginUser(std::string user_ID, std::string password) {
    auto it = users_.find(user_ID);
    
    if (it == users_.end()) {
        std::cout << "User not found.\n";
        return nullptr;
    }
    
    if (it->second->GetPassword() != password) {
        std::cout << "Incorrect password.\n";
        return nullptr;
    }
    
    current_logged_in_user_ = it->second;
    std::cout << "Login successful! Welcome, " << user_ID << "\n";
    return it->second;
}

// Event management
void EventManager::DisplayAllEvents() {
    if (events_.empty()) {
        std::cout << "No events available.\n";
        return;
    }
    
    std::cout << "\n=== All Events ===\n";
    for (const auto& pair : events_) {
        pair.second->DisplayEventInfo();
    }
}

void EventManager::DisplayAvailableEvents() {
    bool found = false;
    
    std::cout << "\n=== Available Events ===\n";
    for (const auto& pair : events_) {
        Event* event = pair.second;
        if (event->IsSalesOpen() && event->GetAvailableInventory() > 0) {
            event->DisplayEventInfo();
            found = true;
        }
    }
    
    if (!found) {
        std::cout << "No available events at this time.\n";
    }
}

Event* EventManager::CreateEventFactory(std::string type, std::string subtype, double price,
                                         std::string ticket_tier, int inventory, Organizer* organizer) {
    int event_id = RetrieveEventID();
    Event* new_event = nullptr;
    
    // Factory pattern - create appropriate event based on type and subtype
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
        std::cout << "Invalid event type or subtype.\n";
    }
    
    return new_event;
}

Event* EventManager::GetEventByID(int event_id) {
    auto it = events_.find(event_id);
    if (it != events_.end()) {
        return it->second;
    }
    return nullptr;
}

// Transaction management
void EventManager::AddTransaction(Transaction* trans) {
    transaction_history_.push_back(trans);
    LogTransactionToCSV(trans);
}

void EventManager::LogTransactionToCSV(Transaction* trans) {
    std::ofstream outfile("transactions.csv", std::ios::app);
    
    if (outfile.is_open()) {
        outfile << trans->GetTransactionID() << ","
                << trans->GetEventID() << ","
                << trans->GetAttendeeID() << ","
                << trans->GetOrganizerID() << ","
                << trans->GetQuantity() << ","
                << trans->GetTicketPrice() << ","
                << trans->GetAttendeeFee() << ","
                << trans->GetOrganizerFee() << ","
                << trans->GetTotalCharged() << ","
                << trans->GetNetToOrganizer() << ","
                << trans->GetStatus() << ","
                << trans->GetTimestamp() << "\n";
        outfile.close();
    }
}

std::vector<Transaction*> EventManager::GetOrganizerTransactions(std::string organizer_id) {
    std::vector<Transaction*> result;
    
    for (Transaction* trans : transaction_history_) {
        if (trans->GetOrganizerID() == organizer_id) {
            result.push_back(trans);
        }
    }
    
    return result;
}

// Timeout management
void EventManager::CheckAndReleaseExpiredHolds() {
    for (auto& pair : events_) {
        pair.second->ReleaseExpiredHolds();
    }
}

// CSV operations
void EventManager::LoadUsersFromCSV(std::string filename) {
    std::ifstream infile(filename);
    
    if (!infile.is_open()) {
        std::cout << "Could not open " << filename << ". Starting with empty user database.\n";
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
    std::cout << "Loaded users from " << filename << "\n";
}

void EventManager::LoadEventsFromCSV(std::string filename) {
    std::ifstream infile(filename);
    
    if (!infile.is_open()) {
        std::cout << "Could not open " << filename << ". Starting with empty event database.\n";
        return;
    }
    
    std::string line;
    std::getline(infile, line); // Skip header
    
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
        
        // Find organizer
        auto it = users_.find(organizer_id);
        if (it != users_.end() && it->second->GetRole() == "Organizer") {
            Organizer* org = dynamic_cast<Organizer*>(it->second);
            if (org) {
                double price = std::stod(price_str);
                int inventory = std::stoi(inventory_str);
                
                CreateEventFactory(type, subtype, price, tier, inventory, org);
            }
        }
    }
    
    infile.close();
    std::cout << "Loaded events from " << filename << "\n";
}

// Helper methods
void EventManager::ClearScreen() {
    // Simple clear screen - works on most terminals
    std::cout << "\n\n\n\n\n";
}

void EventManager::WaitForEnter() {
    std::cout << "\nPress Enter to continue...";
    std::cin.ignore();
    std::cin.get();
}

// Main menu operations
void EventManager::RunMainMenu() {
    bool running = true;
    
    std::cout << "===========================================\n";
    std::cout << "  Welcome to EventPass Ticket Manager!\n";
    std::cout << "===========================================\n\n";
    
    while (running) {
        std::cout << "\n========== MAIN MENU ==========\n";
        std::cout << "1. Login as Organizer\n";
        std::cout << "2. Login as Attendee\n";
        std::cout << "3. Create Organizer Account\n";
        std::cout << "4. Create Attendee Account\n";
        std::cout << "5. View All Events\n";
        std::cout << "0. Exit\n";
        std::cout << "===============================\n";
        std::cout << "Enter choice: ";
        
        int choice;
        std::cin >> choice;
        std::cin.ignore();
        
        if (choice == 0) {
            running = false;
            std::cout << "\nThank you for using EventPass! Goodbye.\n";
            break;
        }
        
        if (choice == 1 || choice == 2) {
            // Login
            std::string user_id, password;
            std::cout << "Enter User ID: ";
            std::getline(std::cin, user_id);
            std::cout << "Enter Password: ";
            std::getline(std::cin, password);
            
            User* user = LoginUser(user_id, password);
            
            if (user) {
                if (user->GetRole() == "Organizer") {
                    Organizer* org = dynamic_cast<Organizer*>(user);
                    if (org) RunOrganizerMenu(org);
                } else if (user->GetRole() == "Attendee") {
                    Attendee* att = dynamic_cast<Attendee*>(user);
                    if (att) RunAttendeeMenu(att);
                }
                
                // Check expired holds after user logs out
                CheckAndReleaseExpiredHolds();
            }
        } else if (choice == 3 || choice == 4) {
            // Create account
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
            
            // Auto-login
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
            std::cout << "Invalid choice. Please try again.\n";
        }
    }
}

void EventManager::RunOrganizerMenu(Organizer* org) {
    bool logged_in = true;
    
    while (logged_in) {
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
                
                std::cout << "\nEvent Types: Music, Sports, Theatre, Convention, Workshop\n";
                std::cout << "Enter event type: ";
                std::getline(std::cin, type);
                
                std::cout << "\nSubtypes:\n";
                std::cout << "Music: Pop, Rock, Jazz\n";
                std::cout << "Sports: Baseball, Football, Basketball\n";
                std::cout << "Theatre: Comedy, Drama, Musical\n";
                std::cout << "Convention: Comics, Coins, Technology\n";
                std::cout << "Workshop: Cars, Airplanes, Photography\n";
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
            case 2: // View my events
                org->DisplayUserEvents();
                WaitForEnter();
                break;
            case 3: { // Open event sales
                int event_id;
                std::cout << "Enter Event ID: ";
                std::cin >> event_id;
                std::cin.ignore();
                org->OpenEventSales(event_id);
                WaitForEnter();
                break;
            }
            case 4: { // Close event sales
                int event_id;
                std::cout << "Enter Event ID: ";
                std::cin >> event_id;
                std::cin.ignore();
                org->CloseEventSales(event_id);
                WaitForEnter();
                break;
            }
            case 5: { // View sales data
                int event_id;
                std::cout << "Enter Event ID: ";
                std::cin >> event_id;
                std::cin.ignore();
                org->ViewEventSalesData(event_id);
                WaitForEnter();
                break;
            }
            case 6: // View transaction history
                org->ViewTransactionHistory();
                WaitForEnter();
                break;
            case 7: { // View historical pricing
                std::string type;
                std::cout << "Enter event type: ";
                std::getline(std::cin, type);
                org->ViewHistoricalPricing(type);
                WaitForEnter();
                break;
            }
            case 8: // Check balance
                std::cout << "Account Balance: $" << std::fixed << std::setprecision(2) 
                          << org->GetAccountBalance() << "\n";
                WaitForEnter();
                break;
            case 9: { // Update password
                std::string new_password;
                std::cout << "Enter new password: ";
                std::getline(std::cin, new_password);
                org->SetPassword(new_password);
                std::cout << "Password updated successfully.\n";
                WaitForEnter();
                break;
            }
            case 0: // Logout
                logged_in = false;
                std::cout << "Logging out...\n";
                break;
            default:
                std::cout << "Invalid choice. Please try again.\n";
                WaitForEnter();
        }
    }
}

void EventManager::RunAttendeeMenu(Attendee* att) {
    bool logged_in = true;
    
    while (logged_in) {
        att->DisplayMenu();
        std::cout << "Enter choice: ";
        
        int choice;
        std::cin >> choice;
        std::cin.ignore();
        
        switch (choice) {
            case 1: // View available events
                DisplayAvailableEvents();
                WaitForEnter();
                break;
            case 2: { // Hold tickets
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
            case 3: { // Purchase held tickets
                int event_id;
                std::cout << "Enter Event ID: ";
                std::cin >> event_id;
                std::cin.ignore();
                
                att->PurchaseHeldTickets(event_id);
                WaitForEnter();
                break;
            }
            case 4: // View my tickets
                att->ViewPurchasedTickets();
                WaitForEnter();
                break;
            case 5: // View event history
                att->ViewEventHistory();
                WaitForEnter();
                break;
            case 6: // Check balance
                std::cout << "Account Balance: $" << std::fixed << std::setprecision(2) 
                          << att->GetAccountBalance() << "\n";
                WaitForEnter();
                break;
            case 7: { // Update password
                std::string new_password;
                std::cout << "Enter new password: ";
                std::getline(std::cin, new_password);
                att->SetPassword(new_password);
                std::cout << "Password updated successfully.\n";
                WaitForEnter();
                break;
            }
            case 0: // Logout
                logged_in = false;
                std::cout << "Logging out...\n";
                break;
            default:
                std::cout << "Invalid choice. Please try again.\n";
                WaitForEnter();
        }
    }
}
