# EventPass Design Document

## Overview
This document describes the design for EventPass, a ticket management system for CS class. The system handles different types of users (organizers and attendees), events, and ticket sales with fees.

---

## 1. User Classes

### Base User Class

| Method | What it does | Calls |
| :--- | :--- | :--- |
| `User(string name, string email, string pass, double money)` | Creates a new user | None |
| `virtual ~User()` | Destructor | None |
| `int getId()` | Gets user's ID | None |
| `string getName()` | Gets username | None |
| `string getEmail()` | Gets email | None |
| `double getMoney()` | Gets account balance | None |
| `void setMoney(double amt)` | Sets account balance | None |
| `bool checkPassword(string pass)` | Checks if password is correct | None |
| `virtual void showMenu() = 0` | Shows menu (different for each type) | Depends on user type |
| `virtual string getType() = 0` | Gets user type | None |
| `static int getNextId()` | Makes a new unique ID | None |

**Data:**
- `static int nextId_` - for making IDs
- `int id_` - user's ID
- `string name_` - username
- `string email_` - email
- `string password_` - password
- `double money_` - how much money they have

### Organizer Class (inherits from User)

| Method | What it does | Calls |
| :--- | :--- | :--- |
| `Organizer(string name, string email, string pass, double money, string org)` | Creates organizer | User constructor |
| `void showMenu()` | Shows organizer menu | Different organizer functions |
| `string getType()` | Returns "Organizer" | None |
| `void makeEvent()` | Makes a new event | EventFactory::makeEvent(), EventManager::addEvent() |
| `void seeMyEvents()` | Shows organizer's events | EventManager::getOrgEvents() |
| `void seeSales()` | Shows sales info | EventManager::getSales() |
| `void startSelling(int eventId)` | Starts ticket sales | Event::setStatus() |
| `void stopSelling(int eventId)` | Stops ticket sales | Event::setStatus() |

**Extra Data:**
- `string orgName_` - organization name
- `vector<int> myEvents_` - events they made

### Attendee Class (inherits from User)

| Method | What it does | Calls |
| :--- | :--- | :--- |
| `Attendee(string name, string email, string pass, double money)` | Creates attendee | User constructor |
| `void showMenu()` | Shows attendee menu | Different attendee functions |
| `string getType()` | Returns "Attendee" | None |
| `void seeEvents()` | Shows available events | EventManager::getEvents() |
| `void buyTicket(int eventId, string tier, int num)` | Buys tickets | Event::holdTickets(), Transaction::doIt() |
| `void seeMyTickets()` | Shows tickets I bought | EventManager::getMyTickets() |

**Extra Data:**
- `vector<int> myTickets_` - tickets they bought

---

## 2. Event Classes

### Base Event Class

| Method | What it does | Calls |
| :--- | :--- | :--- |
| `Event(string name, int orgId, string place, string date)` | Creates event | None |
| `virtual ~Event()` | Destructor | None |
| `int getId()` | Gets event ID | None |
| `string getName()` | Gets event name | None |
| `virtual string getCategory() = 0` | Gets category (Music, Sports, etc) | None |
| `virtual string getType() = 0` | Gets type (Concert, Game, etc) | None |
| `virtual double getFees(double price) = 0` | Calculates fees | None |
| `void setStatus(string status)` | Sets if tickets available | None |
| `bool holdTickets(int num, string tier)` | Holds tickets for 15 min | Timer::start() |
| `bool releaseTickets(int num, string tier)` | Releases held tickets | None |
| `bool sellTickets(int num, string tier)` | Actually sells tickets | None |
| `int checkAvailable(string tier)` | Checks how many tickets left | None |
| `double getPrice(string tier)` | Gets ticket price | None |
| `static int getNextId()` | Makes unique event ID | None |

**Data:**
- `static int nextId_` - for making IDs
- `int id_` - event ID
- `string name_` - event name
- `int orgId_` - who made it
- `string place_` - where it is
- `string date_` - when it is
- `string status_` - Available, Limited, SoldOut
- `map<string, int> totalTickets_` - how many tickets total
- `map<string, int> availableTickets_` - how many left
- `map<string, double> prices_` - prices for each tier

### Music Events (3 levels)

#### MusicEvent (inherits from Event)
- `string getCategory()` - returns "Music"
- `void setArtist(string artist)` - sets the artist
- Extra data: `string artist_`

#### Concert (inherits from MusicEvent)  
- `string getType()` - returns "Concert"
- `void setLength(int mins)` - how long the concert is
- Extra data: `int length_`

#### RockConcert (inherits from Concert)
- `double getFees(double price)` - adds 10% fee
- Extra data: `double feePct_ = 0.10`

*Similar structure for:*
- **PopConcert** (10% fee)
- **MetalConcert** (12% fee)

### Sports Events (3 levels)

#### SportsEvent (inherits from Event)
- `string getCategory()` - returns "Sports"
- `void setTeams(string home, string away)` - sets teams
- Extra data: `string homeTeam_`, `string awayTeam_`

#### Game (inherits from SportsEvent)
- `string getType()` - returns "Game"  
- Extra data: `string league_`

#### BasketballGame (inherits from Game)
- `double getFees(double price)` - adds 11% fee
- Extra data: `double feePct_ = 0.11`

*Similar for:*
- **FootballGame** (12% fee)
- **BaseballGame** (10% fee)

### Theater Events (3 levels)

#### TheaterEvent (inherits from Event)
- `string getCategory()` - returns "Theater"
- Extra data: `string director_`

#### Play (inherits from TheaterEvent)
- `string getType()` - returns "Play"
- Extra data: `string writer_`

#### DramaPlay (inherits from Play)
- `double getFees(double price)` - adds 9% fee
- Extra data: `double feePct_ = 0.09`

*Similar for:*
- **MusicalPlay** (11% fee)
- **ComedyPlay** (8% fee)

### Conference Events (3 levels)

#### ConferenceEvent (inherits from Event)
- `string getCategory()` - returns "Conference"
- Extra data: `vector<string> speakers_`

#### TechConference (inherits from ConferenceEvent)
- `string getType()` - returns "TechConference"
- Extra data: `string topic_`

#### GeneralTech (inherits from TechConference)
- `double getFees(double price)` - adds 8% fee
- Extra data: `double feePct_ = 0.08`

*Similar for:*
- **AIConference** (10% fee)
- **WebConference** (7% fee)

### Workshop Events (3 levels)

#### WorkshopEvent (inherits from Event)
- `string getCategory()` - returns "Workshop"
- Extra data: `int maxPeople_`

#### ArtShow (inherits from WorkshopEvent)
- `string getType()` - returns "ArtShow"
- Extra data: `string artType_`

#### PaintingWorkshop (inherits from ArtShow)
- `double getFees(double price)` - adds 7% fee
- Extra data: `double feePct_ = 0.07`

*Similar for:*
- **SculptureWorkshop** (8% fee)
- **PhotographyWorkshop** (9% fee)

---

## 3. Main System Classes

### EventManager (Singleton)

| Method | What it does | Calls |
| :--- | :--- | :--- |
| `static EventManager* getInstance()` | Gets the one instance | None |
| `void init()` | Starts everything up | loadUsers(), loadEvents() |
| `void addUser(User* u)` | Adds a user | None |
| `void addEvent(Event* e)` | Adds an event | None |
| `User* login(string name, string pass)` | Logs user in | User::checkPassword() |
| `vector<Event*> getEvents()` | Gets all events | None |
| `vector<Event*> getOrgEvents(int orgId)` | Gets organizer's events | None |
| `void doTransaction(Transaction* t)` | Processes a sale | Transaction::run() |
| `vector<Transaction*> getSales(int userId)` | Gets user's transactions | None |
| `void checkHolds()` | Checks if holds expired | Event::releaseTickets() |
| `void loadUsers(string file)` | Loads users from file | CSVReader::readUsers() |
| `void loadEvents(string file)` | Loads events from file | CSVReader::readEvents() |
| `void save()` | Saves everything | CSVWriter::write() |

**Data:**
- `static EventManager* instance_` - the one instance
- `map<int, User*> users_` - all users
- `map<int, Event*> events_` - all events
- `vector<Transaction*> transactions_` - all transactions
- `double totalFees_` - money we made from fees

### EventFactory

| Method | What it does | Calls |
| :--- | :--- | :--- |
| `static Event* makeEvent(string cat, string type, string sub, EventInfo info)` | Makes right type of event | Event constructors |
| `static bool checkValid(string cat, string type)` | Checks if valid combo | None |

### Transaction

| Method | What it does | Calls |
| :--- | :--- | :--- |
| `Transaction(int userId, int eventId, string tier, int num)` | Creates transaction | None |
| `bool check()` | Checks if can do transaction | User::getMoney(), Event::checkAvailable() |
| `bool run()` | Does the transaction | User::setMoney(), Event::sellTickets() |
| `double getTotal()` | Gets total cost | Event::getFees() |
| `string getStatus()` | Gets if it worked | None |
| `static int getNextId()` | Makes transaction ID | None |

**Data:**
- `static int nextId_` - for IDs
- `int id_` - transaction ID  
- `int userId_` - who bought
- `int eventId_` - what event
- `string tier_` - VIP, Standard, or Economy
- `int num_` - how many tickets
- `double cost_` - total cost
- `string status_` - Success or why it failed

---

### HeldTicket (struct)
```cpp
struct HeldTicket {
    int userId;
    int eventId;
    string tier;
    int num;
    Timer* timer;
};
```
