# EventPass Design Document

## Overview
This document describes the design for EventPass, a ticket management system for CS class. The system handles different types of users (organizers and attendees), events, and ticket sales with fees. It includes advanced features like ticket hold/timeout mechanisms and comprehensive transaction tracking.

---

## 1. Event Manager (Singleton)

| Method | What it does | Calls |
| :--- | :--- | :--- |
| `static Instance()` | Singleton accessor - creates EventManager instance on first call and loads CSV data | Private EventManager constructor |
| `static int RetrieveUserID()` | Returns current user_id and increments the static user ID counter | None |
| `static int RetrieveTransactionID()` | Returns current transaction_id and increments the static transaction ID counter | None |
| `static int RetrieveEventID()` | Returns current event_id and increments the static event ID counter | None |
| `AddUser(std::string user_ID, std::string password, std::string role, double starting_balance)` | Creates a new user and stores in user map | User constructor (Organizer or Attendee) |
| `LoginUser(std::string user_ID, std::string password)` | Logs into an existing user after checking credentials; returns pointer to user | None |
| `DisplayAllEvents()` | Displays all existing events with ticket info | Event::DisplayEventInfo() |
| `DisplayAvailableEvents()` | Displays only events with open sales and available tickets | Event::DisplayEventInfo() |
| `CreateEventFactory(std::string type, std::string subtype, double price, std::string ticket_tier, int inventory, Organizer* organizer)` | Factory method - creates appropriate event object based on type | SpecificEventType constructor |
| `GetEventByID(int event_id)` | Retrieves event pointer from events map by ID | None |
| `AddTransaction(Transaction* trans)` | Adds transaction to history and logs to CSV | None |
| `CheckAndReleaseExpiredHolds()` | Scans all events for expired ticket holds and releases them | Event::ReleaseExpiredHolds() |
| `LogTransactionToCSV(Transaction* trans)` | Writes transaction data to CSV file | None |
| `LoadUsersFromCSV(std::string filename)` | Loads user data from CSV file | AddUser() |
| `LoadEventsFromCSV(std::string filename)` | Loads historical event/transaction data from CSV | CreateEventFactory() |
| `RunMainMenu()` | Main program loop - handles role selection and account management | RunOrganizerMenu() or RunAttendeeMenu() |
| `RunOrganizerMenu(Organizer* org)` | Displays and handles organizer-specific menu options | Various Organizer methods |
| `RunAttendeeMenu(Attendee* att)` | Displays and handles attendee-specific menu options | Various Attendee methods |

**Data:**
- `static EventManager* instance_` - Singleton instance pointer
- `static int next_user_id_` - Counter for generating unique user IDs
- `static int next_transaction_id_` - Counter for generating unique transaction IDs
- `static int next_event_id_` - Counter for generating unique event IDs
- `std::map<int, Event*> events_` - Map of event_id to Event pointers
- `std::map<std::string, User*> users_` - Map of user_ID to User pointers
- `std::vector<Transaction*> transaction_history_` - All transactions (successful and failed)
- `User* current_logged_in_user_` - Pointer to currently logged-in user
- `std::ofstream trans_log_writer_` - Output stream for writing transaction log
- `const double ATTENDEE_FEE_PERCENT_` - Fee percentage charged to attendees (e.g., 10%)
- `const double ORGANIZER_FEE_PERCENT_` - Fee percentage deducted from organizers (e.g., 5%)

---

## 2. User (Base Class)

| Method | What it does | Calls |
| :--- | :--- | :--- |
| `User(std::string user_ID, std::string password, std::string role, double starting_balance)` | Constructor - initializes user with credentials and balance | None |
| `virtual ~User()` | Virtual destructor for proper cleanup | None |
| `std::string GetUserID() const` | Returns the user's ID | None |
| `void SetUserID(std::string user_ID)` | Updates user's ID | None |
| `std::string GetPassword() const` | Returns the user's password | None |
| `void SetPassword(std::string password)` | Updates the user's password | None |
| `std::string GetRole() const` | Returns the user's role (Organizer/Attendee) | None |
| `double GetAccountBalance() const` | Returns the user's current account balance | None |
| `virtual void UpdateAccountBalance(double amount)` | Updates money balance (can be positive or negative) | None |
| `void AddUserEvent(Event* event)` | Adds event to user's event list | None |
| `virtual void DisplayUserEvents() const = 0` | Pure virtual - displays user-specific events | None |
| `virtual void DisplayMenu() = 0` | Pure virtual - displays role-specific menu options | None |

**Data:**
- `std::string user_id_` - User's unique username/ID
- `std::string password_` - User's password
- `std::string role_` - User's role ("Organizer" or "Attendee")
- `double account_balance_` - Money balance for purchases/sales
- `std::map<int, Event*> user_events_` - Events associated with this user

---

## 2.a Organizer (Derived from User)

| Method | What it does | Calls |
| :--- | :--- | :--- |
| `Organizer(std::string user_ID, std::string password, double starting_balance)` | Constructor - calls User constructor with "Organizer" role | User::User() |
| `void CreateEvent(std::string type, std::string subtype, double price, std::string ticket_tier, int inventory)` | Creates new event through EventManager factory | EventManager::CreateEventFactory() |
| `void OpenEventSales(int event_id)` | Opens ticket sales for a specific event | Event::SetSalesOpen(true) |
| `void CloseEventSales(int event_id)` | Closes ticket sales for a specific event | Event::SetSalesOpen(false) |
| `void ViewTransactionHistory()` | Displays all transactions for organizer's events | EventManager transaction_history_ |
| `void ViewEventSalesData(int event_id)` | Displays sales statistics for specific event | Event::GetSalesData() |
| `void ViewHistoricalPricing(std::string event_type)` | Shows historical pricing data for similar past events | EventManager events_ |
| `void DisplayUserEvents() const override` | Displays all events created by this organizer | Event::DisplayEventInfo() |
| `void DisplayMenu() override` | Shows organizer-specific menu options | None |
| `void ReceivePayment(double net_amount)` | Credits organizer's account (after platform fee deduction) | UpdateAccountBalance() |

**Data:**
- (Inherits all User data members)

---

## 2.b Attendee (Derived from User)

| Method | What it does | Calls |
| :--- | :--- | :--- |
| `Attendee(std::string user_ID, std::string password, double starting_balance)` | Constructor - calls User constructor with "Attendee" role | User::User() |
| `bool HoldTickets(int event_id, int quantity)` | Attempts to hold tickets for purchase - starts timeout timer | Event::HoldTickets() |
| `bool PurchaseHeldTickets(int event_id)` | Completes purchase of held tickets if conditions met | Event::FinalizePurchase(), ProcessPayment() |
| `bool ProcessPayment(double total_cost)` | Checks balance and deducts payment including attendee fee | UpdateAccountBalance() |
| `void ViewPurchasedTickets()` | Displays all tickets purchased by attendee | user_events_ |
| `void ViewEventHistory()` | Shows history of past events attended | user_events_ (filter by past) |
| `void DisplayUserEvents() const override` | Displays all events attendee has tickets for | Event::DisplayEventInfo() |
| `void DisplayMenu() override` | Shows attendee-specific menu options | None |

**Data:**
- (Inherits all User data members)
- `std::map<int, time_t> held_tickets_timestamps_` - Tracks when tickets were held for timeout

---

## 3. Event (Base Class)

| Method | What it does | Calls |
| :--- | :--- | :--- |
| `Event(int event_id, std::string type, std::string subtype, double ticket_price, std::string ticket_tier, int starting_inventory, Organizer* organizer)` | Event constructor - initializes all event properties | None |
| `virtual ~Event()` | Virtual destructor | None |
| `int GetEventID() const` | Returns unique event ID | None |
| `double GetTicketPrice() const` | Returns base ticket price | None |
| `void SetTicketPrice(double price)` | Updates ticket price | None |
| `std::string GetType() const` | Returns event type (Music, Sports, etc.) | None |
| `std::string GetSubtype() const` | Returns event subtype (Pop, Rock, etc.) | None |
| `std::string GetTicketTier() const` | Returns ticket tier (VIP, Standard, Economy) | None |
| `void SetTicketTier(std::string tier)` | Updates ticket tier | None |
| `std::string GetStatus() const` | Returns ticket status (Available, Limited, SoldOut, ForResale, HELD) | None |
| `void UpdateStatus()` | Updates status based on current inventory | None |
| `int GetAvailableInventory() const` | Returns number of available (not held/sold) tickets | None |
| `int GetTotalInventory() const` | Returns total tickets originally available | None |
| `bool IsSalesOpen() const` | Returns whether sales are currently open | None |
| `void SetSalesOpen(bool open)` | Opens or closes sales for this event | None |
| `Organizer* GetOrganizer() const` | Returns pointer to event organizer | None |
| `bool HoldTickets(Attendee* attendee, int quantity)` | Holds tickets for attendee with timestamp | None |
| `bool ReleaseExpiredHolds()` | Releases tickets whose hold timeout has expired | None |
| `bool FinalizePurchase(Attendee* attendee, int quantity)` | Completes purchase - moves held tickets to sold | None |
| `void DisplayEventInfo() const` | Displays event details (price, tier, status, inventory) | None |
| `std::map<std::string, double> GetSalesData() const` | Returns sales statistics (total sold, revenue, etc.) | None |

**Data:**
- `int event_id_` - Unique event identifier
- `std::string type_` - Event type category (Music, Sports, Theatre, Convention, Workshop)
- `std::string subtype_` - Specific event subtype (Pop, Rock, Baseball, etc.)
- `double ticket_price_` - Base ticket price set by organizer
- `std::string ticket_tier_` - Ticket tier (VIP, Standard, Economy)
- `std::string status_` - Current ticket status (Available, Limited, SoldOut, ForResale, HELD)
- `int total_inventory_` - Original total number of tickets
- `int available_inventory_` - Current available tickets (not held or sold)
- `int held_inventory_` - Tickets currently held by attendees
- `int sold_inventory_` - Tickets that have been purchased
- `bool sales_open_` - Whether sales are currently accepting purchases
- `Organizer* organizer_` - Pointer to organizer who created this event
- `std::map<Attendee*, HeldTicket> held_tickets_map_` - Maps attendees to their held tickets
- `const int HOLD_TIMEOUT_SECONDS_` - Timeout duration for held tickets (e.g., 900 for 15 min)

---

## 3.a EventType (Derived from Event)

| Method | What it does | Calls |
| :--- | :--- | :--- |
| `EventType(int event_id, std::string type, std::string subtype, double price, std::string ticket_tier, int inventory, Organizer* organizer)` | Constructor - calls Event constructor | Event::Event() |
| `virtual ~EventType()` | Virtual destructor | None |

**Data:**
- (Inherits all Event data members)
- May add type-specific data as needed

**List of EventType Classes:**
- `Music` - Musical events
- `Sports` - Sporting events
- `Theatre` - Theatrical performances
- `Convention` - Conventions and expos
- `Workshop` - Educational workshops

---

## 3.b SpecificEventType (Derived from EventType)

| Method | What it does | Calls |
| :--- | :--- | :--- |
| `SpecificEventType(int event_id, std::string type, std::string subtype, double price, std::string ticket_tier, int inventory, Organizer* organizer)` | Constructor - calls EventType constructor | EventType::EventType() |
| `virtual ~SpecificEventType()` | Virtual destructor | None |

**Data:**
- (Inherits all EventType data members)
- May add subtype-specific behaviors

**List of SpecificEventType Classes:**

**Music Subtypes:**
- `Pop`
- `Rock`
- `Jazz`

**Sports Subtypes:**
- `Baseball`
- `Football`
- `Basketball`

**Theatre Subtypes:**
- `Comedy`
- `Drama`
- `Musical`

**Convention Subtypes:**
- `Comics`
- `Coins`
- `Technology`

**Workshop Subtypes:**
- `Cars`
- `Airplanes`
- `Photography`

---

## 4. Transaction (Struct/Class for tracking purchases)

| Method | What it does | Calls |
| :--- | :--- | :--- |
| `Transaction(int trans_id, int event_id, std::string attendee_id, std::string organizer_id, int quantity, double ticket_price, double attendee_fee, double organizer_fee, std::string status, time_t timestamp)` | Constructor - initializes transaction record | None |
| `std::string GetStatusString() const` | Returns human-readable status | None |
| `void DisplayTransaction() const` | Prints transaction details | None |

**Data:**
- `int transaction_id_` - Unique transaction identifier
- `int event_id_` - ID of event for this transaction
- `std::string attendee_id_` - Username of purchasing attendee
- `std::string organizer_id_` - Username of event organizer
- `int quantity_` - Number of tickets in transaction
- `double ticket_price_` - Base price per ticket
- `double attendee_fee_` - Fee charged to attendee
- `double organizer_fee_` - Fee deducted from organizer
- `double total_charged_` - Total amount charged to attendee (price + attendee_fee)
- `double net_to_organizer_` - Net amount paid to organizer (price - organizer_fee)
- `std::string status_` - Transaction status: "Success", "Fail: Timeout", "Fail: Insufficient Funds", "Fail: Ticket Not Held"
- `time_t timestamp_` - When transaction was attempted

---

## 5. HeldTicket (Struct for tracking held tickets)

**Data:**
- `int quantity_` - Number of tickets held
- `time_t hold_start_time_` - When tickets were held
- `Attendee* attendee_` - Pointer to attendee holding tickets

---

## 6. Program Flow (Main Function Pseudocode)

```
MAIN FUNCTION:
1. Get EventManager singleton instance
   - This triggers loading of CSV data in constructor
   
2. Display welcome message

3. MAIN LOOP:
   while (user wants to continue):
      a. Display options:
         - Login as Organizer
         - Login as Attendee
         - Create new Organizer account
         - Create new Attendee account
         - Exit program
      
      b. Get user selection
      
      c. If login:
         - Prompt for user_ID and password
         - Call EventManager::LoginUser()
         - If successful, determine role and call appropriate menu:
           * If Organizer: EventManager::RunOrganizerMenu()
           * If Attendee: EventManager::RunAttendeeMenu()
      
      d. If create account:
         - Prompt for user_ID, password, starting balance
         - Call EventManager::AddUser() with appropriate role
         - Automatically login and call appropriate menu
      
      e. After menu returns (user logged out):
         - Check and release expired ticket holds
         - Return to main menu

4. On exit:
   - Write any pending transaction logs to CSV
   - Clean up EventManager singleton
   - Display goodbye message
```

---

## 7. CSV File Structures

### Users CSV (users.csv)
```
user_id,password,role,account_balance
org1,pass123,Organizer,5000.00
att1,pass456,Attendee,1000.00
att2,pass789,Attendee,500.00
```

### Events/Transactions CSV (event_history.csv)
```
event_id,type,subtype,ticket_price,ticket_tier,inventory,organizer_id,attendee_id,quantity_sold,transaction_date,status
1,Music,Pop,50.00,Standard,100,org1,att1,2,2024-10-15,Success
2,Sports,Football,75.00,VIP,50,org1,att2,1,2024-10-20,Success
3,Theatre,Comedy,30.00,Economy,200,org2,att1,3,2024-10-22,Fail: Insufficient Funds
```

---

## 8. Key Design Patterns Used

### Singleton Pattern
- `EventManager` - ensures single point of control for all system operations

### Factory Pattern
- `EventManager::CreateEventFactory()` - creates appropriate event objects based on type/subtype

### Inheritance and Polymorphism
- `User` → `Organizer`, `Attendee`
- `Event` → `EventType` → `SpecificEventType` (minimum 3 levels)

### Static Members
- User ID counter
- Transaction ID counter
- Event ID counter

---

## 9. Fee Calculations

### For Attendees (paying):
```
Base Ticket Price: $50.00
Attendee Fee (10%): $5.00
Total Charged: $55.00
```

### For Organizers (receiving):
```
Base Ticket Price: $50.00
Organizer Fee (5%): -$2.50
Net Received: $47.50
```

### Platform Revenue:
```
Attendee Fee: $5.00
Organizer Fee: $2.50
Platform Total: $7.50 per ticket
```

---

## 10. Advanced Features Implementation

### Ticket Hold System:
1. Attendee calls `HoldTickets(event_id, quantity)`
2. Event checks if sufficient tickets available
3. If yes:
   - Move tickets from available to held
   - Record hold timestamp
   - Start timeout timer (15 minutes)
4. If timeout expires before purchase:
   - `ReleaseExpiredHolds()` moves tickets back to available
   - Status changes back to Available/Limited

### Purchase Check:
Before finalizing purchase, verify:
1. Tickets are still held by this attendee (not expired)
2. Attendee balance ≥ (ticket_price + attendee_fee) × quantity
3. Only if both conditions met:
   - Finalize transaction
   - Deduct from attendee
   - Credit organizer (minus organizer fee)
   - Record transaction as "Success"

### Transaction History:
- Every purchase attempt creates a Transaction object
- Status recorded as: Success, Fail: Timeout, Fail: Insufficient Funds, Fail: Ticket Not Held
- Organizers can view all transactions for their events
- System logs all transactions to CSV

---

## Notes:
- All monetary values use `double` type
- Timestamps use `time_t` from `<ctime>`
- Fee percentages should be defined as constants
- CSV parsing should handle errors gracefully
- System should check for expired holds periodically (e.g., before each purchase attempt or on menu display)
