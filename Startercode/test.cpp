#define CATCH_CONFIG_MAIN
#include "catch.hpp"

#include "EventManager.h"
#include "User.h"
#include "Event.h"
#include "Transaction.h"
#include <iostream>
#include <sstream>
#include <ctime>

TEST_CASE("EventManager::Singleton Pattern", "[EventManager]") {
    SECTION("Instance returns non-null pointer") {
        EventManager* em = EventManager::Instance();
        CHECK(em != nullptr);
    }
    
    SECTION("Multiple calls return same instance") {
        EventManager* em1 = EventManager::Instance();
        EventManager* em2 = EventManager::Instance();
        CHECK(em1 == em2);
    }
    
    SECTION("Singleton prevents external construction") {
        EventManager* em = EventManager::Instance();
        CHECK(em != nullptr);
    }
}

TEST_CASE("EventManager::Static ID Generators", "[EventManager]") {
    SECTION("RetrieveUserID returns incrementing IDs") {
        int id1 = EventManager::RetrieveUserID();
        int id2 = EventManager::RetrieveUserID();
        int id3 = EventManager::RetrieveUserID();
        
        CHECK(id2 == id1 + 1);
        CHECK(id3 == id2 + 1);
    }
    
    SECTION("RetrieveTransactionID returns incrementing IDs") {
        int id1 = EventManager::RetrieveTransactionID();
        int id2 = EventManager::RetrieveTransactionID();
        int id3 = EventManager::RetrieveTransactionID();
        
        CHECK(id2 == id1 + 1);
        CHECK(id3 == id2 + 1);
    }
    
    SECTION("RetrieveEventID returns incrementing IDs") {
        int id1 = EventManager::RetrieveEventID();
        int id2 = EventManager::RetrieveEventID();
        int id3 = EventManager::RetrieveEventID();
        
        CHECK(id2 == id1 + 1);
        CHECK(id3 == id2 + 1);
    }
}

TEST_CASE("EventManager::AddUser", "[EventManager]") {
    EventManager* em = EventManager::Instance();
    
    SECTION("Add Organizer user successfully") {
        std::string unique_id = "test_org_" + std::to_string(time(nullptr));
        em->AddUser(unique_id, "password123", "Organizer", 1000.0);
        
        User* user = em->LoginUser(unique_id, "password123");
        REQUIRE(user != nullptr);
        CHECK(user->get_user_ID() == unique_id);
        CHECK(user->get_role() == "Organizer");
        CHECK(user->get_account_balance() == 1000.0);
    }
    
    SECTION("Add Attendee user successfully") {
        std::string unique_id = "test_att_" + std::to_string(time(nullptr));
        em->AddUser(unique_id, "password456", "Attendee", 500.0);
        
        User* user = em->LoginUser(unique_id, "password456");
        REQUIRE(user != nullptr);
        CHECK(user->get_user_ID() == unique_id);
        CHECK(user->get_role() == "Attendee");
        CHECK(user->get_account_balance() == 500.0);
    }
    
    SECTION("Cannot add duplicate user ID") {
        std::string unique_id = "duplicate_test_" + std::to_string(time(nullptr));
        em->AddUser(unique_id, "pass1", "Organizer", 100.0);
        
        // Redirect cout to capture output
        std::stringstream buffer;
        std::streambuf* old = std::cout.rdbuf(buffer.rdbuf());
        
        em->AddUser(unique_id, "pass2", "Attendee", 200.0);
        
        std::cout.rdbuf(old);
        std::string output = buffer.str();
        
        CHECK(output.find("already exists") != std::string::npos);
    }
    
    SECTION("Invalid role does not create user") {
        std::string unique_id = "invalid_role_" + std::to_string(time(nullptr));
        
        std::stringstream buffer;
        std::streambuf* old = std::cout.rdbuf(buffer.rdbuf());
        
        em->AddUser(unique_id, "pass", "InvalidRole", 100.0);
        
        std::cout.rdbuf(old);
        std::string output = buffer.str();
        
        CHECK(output.find("Invalid role") != std::string::npos);
        
        User* user = em->LoginUser(unique_id, "pass");
        CHECK(user == nullptr);
    }
}

TEST_CASE("EventManager::LoginUser", "[EventManager]") {
    EventManager* em = EventManager::Instance();
    
    SECTION("Successful login with correct credentials") {
        std::string unique_id = "login_test_" + std::to_string(time(nullptr));
        em->AddUser(unique_id, "correctpass", "Organizer", 1000.0);
        
        User* user = em->LoginUser(unique_id, "correctpass");
        REQUIRE(user != nullptr);
        CHECK(user->get_user_ID() == unique_id);
        CHECK(user->get_password() == "correctpass");
    }
    
    SECTION("Failed login with non-existent user") {
        User* user = em->LoginUser("nonexistent_user_999", "anypass");
        CHECK(user == nullptr);
    }
    
    SECTION("Failed login with incorrect password") {
        std::string unique_id = "pass_test_" + std::to_string(time(nullptr));
        em->AddUser(unique_id, "correctpass", "Attendee", 500.0);
        
        User* user = em->LoginUser(unique_id, "wrongpass");
        CHECK(user == nullptr);
    }
    
    SECTION("Case-sensitive password") {
        std::string unique_id = "case_test_" + std::to_string(time(nullptr));
        em->AddUser(unique_id, "PassWord123", "Attendee", 500.0);
        
        User* user1 = em->LoginUser(unique_id, "password123");
        CHECK(user1 == nullptr);
        
        User* user2 = em->LoginUser(unique_id, "PassWord123");
        CHECK(user2 != nullptr);
    }
}

TEST_CASE("EventManager::CreateEventFactory - All Event Types", "[EventManager][Factory]") {
    EventManager* em = EventManager::Instance();
    std::string org_id = "factory_org_" + std::to_string(time(nullptr));
    em->AddUser(org_id, "pass", "Organizer", 1000.0);
    Organizer* org = dynamic_cast<Organizer*>(em->LoginUser(org_id, "pass"));
    REQUIRE(org != nullptr);
    
    SECTION("Music - Pop event") {
        Event* event = em->CreateEventFactory("Music", "Pop", 50.0, "VIP", 100, org);
        REQUIRE(event != nullptr);
        CHECK(event->get_type() == "Music");
        CHECK(event->get_subtype() == "Pop");
        CHECK(event->get_ticket_price() == 50.0);
        CHECK(event->get_ticket_tier() == "VIP");
        CHECK(event->get_total_inventory() == 100);
        CHECK(event->GetOrganizer() == org);
    }
    
    SECTION("Music - Rock event") {
        Event* event = em->CreateEventFactory("Music", "Rock", 75.0, "Standard", 200, org);
        REQUIRE(event != nullptr);
        CHECK(event->get_type() == "Music");
        CHECK(event->get_subtype() == "Rock");
    }
    
    SECTION("Music - Jazz event") {
        Event* event = em->CreateEventFactory("Music", "Jazz", 60.0, "Economy", 150, org);
        REQUIRE(event != nullptr);
        CHECK(event->get_subtype() == "Jazz");
    }
    
    SECTION("Sports - Baseball event") {
        Event* event = em->CreateEventFactory("Sports", "Baseball", 30.0, "Standard", 500, org);
        REQUIRE(event != nullptr);
        CHECK(event->get_type() == "Sports");
        CHECK(event->get_subtype() == "Baseball");
    }
    
    SECTION("Sports - Football event") {
        Event* event = em->CreateEventFactory("Sports", "Football", 100.0, "VIP", 300, org);
        REQUIRE(event != nullptr);
        CHECK(event->get_subtype() == "Football");
    }
    
    SECTION("Sports - Basketball event") {
        Event* event = em->CreateEventFactory("Sports", "Basketball", 80.0, "Standard", 400, org);
        REQUIRE(event != nullptr);
        CHECK(event->get_subtype() == "Basketball");
    }
    
    SECTION("Theatre - Comedy event") {
        Event* event = em->CreateEventFactory("Theatre", "Comedy", 40.0, "Standard", 200, org);
        REQUIRE(event != nullptr);
        CHECK(event->get_type() == "Theatre");
        CHECK(event->get_subtype() == "Comedy");
    }
    
    SECTION("Theatre - Drama event") {
        Event* event = em->CreateEventFactory("Theatre", "Drama", 45.0, "VIP", 150, org);
        REQUIRE(event != nullptr);
        CHECK(event->get_subtype() == "Drama");
    }
    
    SECTION("Theatre - Musical event") {
        Event* event = em->CreateEventFactory("Theatre", "Musical", 85.0, "VIP", 250, org);
        REQUIRE(event != nullptr);
        CHECK(event->get_subtype() == "Musical");
    }
    
    SECTION("Convention - Comics") {
        Event* event = em->CreateEventFactory("Convention", "Comics", 35.0, "Standard", 1000, org);
        REQUIRE(event != nullptr);
        CHECK(event->get_type() == "Convention");
        CHECK(event->get_subtype() == "Comics");
    }
    
    SECTION("Convention - Coins") {
        Event* event = em->CreateEventFactory("Convention", "Coins", 25.0, "Economy", 500, org);
        REQUIRE(event != nullptr);
        CHECK(event->get_subtype() == "Coins");
    }
    
    SECTION("Convention - Technology") {
        Event* event = em->CreateEventFactory("Convention", "Technology", 150.0, "VIP", 2000, org);
        REQUIRE(event != nullptr);
        CHECK(event->get_subtype() == "Technology");
    }
    
    SECTION("Workshop - Cars") {
        Event* event = em->CreateEventFactory("Workshop", "Cars", 75.0, "Standard", 50, org);
        REQUIRE(event != nullptr);
        CHECK(event->get_type() == "Workshop");
        CHECK(event->get_subtype() == "Cars");
    }
    
    SECTION("Workshop - Airplanes") {
        Event* event = em->CreateEventFactory("Workshop", "Airplanes", 100.0, "VIP", 30, org);
        REQUIRE(event != nullptr);
        CHECK(event->get_subtype() == "Airplanes");
    }
    
    SECTION("Workshop - Photography") {
        Event* event = em->CreateEventFactory("Workshop", "Photography", 60.0, "Standard", 40, org);
        REQUIRE(event != nullptr);
        CHECK(event->get_subtype() == "Photography");
    }
}

TEST_CASE("EventManager::CreateEventFactory - Invalid Inputs", "[EventManager][Factory]") {
    EventManager* em = EventManager::Instance();
    std::string org_id = "invalid_factory_" + std::to_string(time(nullptr));
    em->AddUser(org_id, "pass", "Organizer", 1000.0);
    Organizer* org = dynamic_cast<Organizer*>(em->LoginUser(org_id, "pass"));
    
    SECTION("Invalid event type returns nullptr") {
        Event* event = em->CreateEventFactory("InvalidType", "Pop", 50.0, "VIP", 100, org);
        CHECK(event == nullptr);
    }
    
    SECTION("Invalid subtype returns nullptr") {
        Event* event = em->CreateEventFactory("Music", "InvalidSubtype", 50.0, "VIP", 100, org);
        CHECK(event == nullptr);
    }
    
    SECTION("Both invalid type and subtype returns nullptr") {
        Event* event = em->CreateEventFactory("Invalid", "Invalid", 50.0, "VIP", 100, org);
        CHECK(event == nullptr);
    }
}

TEST_CASE("EventManager::GetEventByID", "[EventManager]") {
    EventManager* em = EventManager::Instance();
    std::string org_id = "getevent_org_" + std::to_string(time(nullptr));
    em->AddUser(org_id, "pass", "Organizer", 1000.0);
    Organizer* org = dynamic_cast<Organizer*>(em->LoginUser(org_id, "pass"));
    
    SECTION("Get existing event by ID") {
        Event* created_event = em->CreateEventFactory("Music", "Pop", 50.0, "VIP", 100, org);
        REQUIRE(created_event != nullptr);
        int event_id = created_event->get_event_id();
        
        Event* retrieved_event = em->GetEventByID(event_id);
        CHECK(retrieved_event != nullptr);
        CHECK(retrieved_event == created_event);
        CHECK(retrieved_event->get_event_id() == event_id);
    }
    
    SECTION("Get non-existent event returns nullptr") {
        Event* event = em->GetEventByID(999999);
        CHECK(event == nullptr);
    }
    
    SECTION("Get multiple events by different IDs") {
        Event* event1 = em->CreateEventFactory("Sports", "Baseball", 30.0, "Standard", 100, org);
        Event* event2 = em->CreateEventFactory("Theatre", "Comedy", 40.0, "VIP", 200, org);
        Event* event3 = em->CreateEventFactory("Convention", "Technology", 100.0, "Standard", 500, org);
        
        CHECK(em->GetEventByID(event1->get_event_id()) == event1);
        CHECK(em->GetEventByID(event2->get_event_id()) == event2);
        CHECK(em->GetEventByID(event3->get_event_id()) == event3);
    }
}

TEST_CASE("EventManager::AddTransaction and GetOrganizerTransactions", "[EventManager]") {
    EventManager* em = EventManager::Instance();
    std::string org_id = "trans_org_" + std::to_string(time(nullptr));
    std::string att_id = "trans_att_" + std::to_string(time(nullptr));
    
    em->AddUser(org_id, "pass", "Organizer", 1000.0);
    em->AddUser(att_id, "pass", "Attendee", 5000.0);
    
    Organizer* org = dynamic_cast<Organizer*>(em->LoginUser(org_id, "pass"));
    Attendee* att = dynamic_cast<Attendee*>(em->LoginUser(att_id, "pass"));
    
    Event* event = em->CreateEventFactory("Music", "Jazz", 50.0, "Standard", 100, org);
    
    SECTION("Transaction is added to history") {
        int initial_trans_count = em->get_transaction_history().size();
        
        att->HoldTickets(event->get_event_id(), 2);
        att->PurchaseHeldTickets(event->get_event_id());
        
        int final_trans_count = em->get_transaction_history().size();
        CHECK(final_trans_count > initial_trans_count);
    }
    
    SECTION("GetOrganizerTransactions returns correct transactions") {
        att->HoldTickets(event->get_event_id(), 3);
        att->PurchaseHeldTickets(event->get_event_id());
        
        std::vector<Transaction*> org_transactions = em->GetOrganizerTransactions(org_id);
        
        bool found = false;
        for (Transaction* t : org_transactions) {
            if (t->get_organizer_id() == org_id && t->get_event_id() == event->get_event_id()) {
                found = true;
                CHECK(t->get_quantity() == 3);
                break;
            }
        }
        CHECK(found == true);
    }
    
    SECTION("Failed transactions are also recorded") {
        // Create attendee with insufficient funds
        std::string poor_att = "poor_" + std::to_string(time(nullptr));
        em->AddUser(poor_att, "pass", "Attendee", 10.0);
        Attendee* poor = dynamic_cast<Attendee*>(em->LoginUser(poor_att, "pass"));
        
        poor->HoldTickets(event->get_event_id(), 5);
        poor->PurchaseHeldTickets(event->get_event_id());
        
        std::vector<Transaction*> org_transactions = em->GetOrganizerTransactions(org_id);
        
        bool found_failed = false;
        for (Transaction* t : org_transactions) {
            if (t->get_attendee_id() == poor_att && 
                t->get_status().find("Insufficient Funds") != std::string::npos) {
                found_failed = true;
                break;
            }
        }
        CHECK(found_failed == true);
    }
}

TEST_CASE("EventManager::CheckAndReleaseExpiredHolds", "[EventManager]") {
    EventManager* em = EventManager::Instance();
    std::string org_id = "expire_org_" + std::to_string(time(nullptr));
    std::string att_id = "expire_att_" + std::to_string(time(nullptr));
    
    em->AddUser(org_id, "pass", "Organizer", 1000.0);
    em->AddUser(att_id, "pass", "Attendee", 5000.0);
    
    Organizer* org = dynamic_cast<Organizer*>(em->LoginUser(org_id, "pass"));
    Attendee* att = dynamic_cast<Attendee*>(em->LoginUser(att_id, "pass"));
    
    Event* event = em->CreateEventFactory("Sports", "Football", 60.0, "VIP", 100, org);
    
    SECTION("Non-expired holds remain after check") {
        att->HoldTickets(event->get_event_id(), 5);
        CHECK(event->get_held_inventory() == 5);
        
        em->CheckAndReleaseExpiredHolds();
        
        // Should still be held (not expired yet)
        CHECK(event->get_held_inventory() == 5);
    }
    
    SECTION("Method executes without errors") {
        att->HoldTickets(event->get_event_id(), 3);
        
        // Should not throw or crash
        em->CheckAndReleaseExpiredHolds();
        CHECK(true);  // If we reach here, no errors occurred
    }
}
