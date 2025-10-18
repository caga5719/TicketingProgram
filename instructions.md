# HW 3: EventPass Ticket Manager

## Overview

We will build *EventPass*, a C++ command-line application that works like a simplified version of popular ticketing platforms like Ticketmaster. It will use object-oriented programming concepts like inheritance, dynamic dispatch, static members, and design patterns. The main challenge is creating a system that manages different user roles, handles payments with fees, and simulates the fast-paced nature of high-demand ticket sales.

* [Objectives](#objectives)
* [Instructions](#instructions)
	* [Minimum Viable Product](#mvp)
	* [Advanced Features](#advanced)
* [Design and Code Skeleton (Deliverable 1)](#deliverable_1)
* [Full Application (Deliverable 2)](#deliverable_2)
* [Style and Comments](#style-and-comments)
* [Resources](#resources)
* [Grading Rubric](#rubric)

---

## Objectives <a name="objectives"></a>

* Develop familiarity with the concept of `static`
* Design and build a multi-object system using Inheritance and Dynamic Dispatch
* Implement the Singleton pattern for centralized control
* Implement and apply the Factory design pattern
* Manage different user roles within the system
* Handle payment processing including service fees
* Simulate features of high-demand ticket sales

---

## Instructions<a name="instructions"></a>

You’ll build a command-line event ticketing platform where attendees can browse and purchase tickets, and organizers can create events and track sales. You have the freedom to design how everything works, but the experience should be smooth, intuitive, and free from excessive platform fees.

To manage the size and complexity of the project, the assignment is split into two parts:
* **Minimum Viable Product (MVP):** Build a fully working ticketing system that uses key object-oriented programming principles.
* **Advanced Features:** Add realistic transaction logic that simulates how ticketing systems behave under pressure (e.g., high-demand events, timeouts, etc.).

## Minimum Viable Product<a name="mvp"></a>

The MVP represents the foundational version of your event ticketing platform, focusing on implementing basic ticket sales functionality. It should leverage core object-oriented programming principles, such as inheritance, dynamic dispatch, and design patterns, to manage user roles, handle event creation, and process ticket purchases efficiently.

### Design Requirements

* The system must revolve around an `EventManager` class, implemented as a `Singleton`. This class will serve as the central control point for all data and actions within the platform.
* Use static members for managing global state, like generating unique IDs for users, events, and transactions.
* Your user system should be based on inheritance:
	- Start with a base `User` class
	- Create two derived types: `Organizer` (who posts events) and `Attendee` (who buys tickets)
The event catalog must follow an inheritance structure:
	- Implement at least *five event categories* (e.g., Music, Sports, Theater, Conference, Workshop).
	- Each category should have a minimum of *three levels of inheritance*. Example: `Event -> EventType -> SpecificEvent`.
	- All events should have a *base ticket price* at which the sales will start.
	- The Organizer must indicate the event type (e.g., Concert, Game, Play) and ticket tier (e.g., VIP, Standard, Economy) when creating the event.
	- The ticket status can be one of these: *Available, Limited, SoldOut, ForResale*.
	- Depending on the event, additional behaviors and data points can be added to the classes as needed.
* When an `Organizer` posts a new event, use the `Factory` pattern to create the correct event object.
* Organizers can close events once they have finished or sold out, ensuring no further tickets can be purchased.
* **External data:** Load initial users and transaction data from CSV files.
	- This should include relevant details for both attendees and organizers, such as user roles, account balances, and other user-specific data.
* **Payment:** implementing real-world credit card transaction processing is out of scope and not required.
	- Users (attendees and organizers) will have a fictional `account_balance_` associated with their accounts.
	- All ticket purchases and sales will be processed by deducting from the attendee's balance and adding to the organizer’s balance. 

### Sales Logic and Fees

You'll implement the basic sales flow with a transparent fee structure for every ticket sold. Here’s how it works:
* Organizers should be able to manage sales:
	- Reopen sales for events that haven't sold out (but not for completed events).
 	- Close events once they are no longer available for sale.
* An Attendee can purchase tickets only if:
	- Sales are active for the event.
	- Tickets are available.
	- The Attendee’s fictional `account_balance_` can cover the total cost, which includes both the ticket price and the fees.
* Fee Structure:
	- **Attendee Fee:** An additional service fee, calculated as a percentage of the ticket price, which the Attendee pays on top of the event’s listed ticket price.
	- **Organizer Fee:** A percentage deducted from the event’s listed ticket price, which reduces the payout the Organizer receives.
	- The exact percentage for these fees is up to you to decide but should be consistently applied to all transactions.
* On a successful purchase:
	- The system deducts the correct number of tickets from the event’s inventory.
	- The Attendee’s balance is debited by the total cost, which includes both the ticket price and the fees.
	- The net ticket price (after deducting the Organizer's fee) is credited to the Organizer’s balance.
* Fees should be clearly communicated within the program’s logic and outputs. For example, when displaying transaction details, both the Attendee and Organizer should see the breakdown of ticket prices and fees.


## Advanced Features <a name="advanced"></a>

Once your MVP is complete, move on to the more complex features that simulate a real-world ticketing system under pressure.

### Ticket Hold & Timeout

* When an Attendee starts a purchase, the selected tickets should move to a `HELD` state.
* Start a timer (e.g., 15 minutes) on the held tickets.
* If the purchase is not completed in time, tickets are moved back to `AVAILABLE`.
* The `EventManager` will automatically check for expired holds and release tickets when necessary.

### Puchase Check

Before finalizing a transaction:
* Make sure the tickets are still held by the Attendee (the timer hasn't expired).
* Make sure the Attendee’s balance can cover the total cost (including fees).

Only when both conditions are met should the system:
* Finalize the transaction
* Deduct the total amount from the Attendee
* Transfer the net amount to the Organizer after deducting fees.

### Transaction History

Organizers should have access to the full transaction history via their menu. Track and log every transaction attempt.
For example:
* `Success`
* `Fail: Timeout`
* `Fail: Insufficient Funds`
* `Fail: Ticket Not Held`

### Extra Credit:

For extra credit, your design will be evaluated based on its clarity, flexibility, and efficiency. This includes well-structured inheritance, appropriate design patterns, and optimized performance for handling operations like ticket sales and transactions.

--- 

## Design and Code Skeleton (Deliverable 1) <a name="deliverable_1"></a>

The first deliverable focuses on the design for this homework. Your design document should closely resemble the document you created in HW1 when designing the provided code. Think through all the required classes, design patterns, methods, and other essential components that will be part of your system.

Your submission for this deliverable must include the following:
1. A **PDF document** that contains:
	- The **interfaces** of your classes, including the methods they will implement, as well as the methods they will call or use.
	- The **data members** of your classes, detailing the variables and data structures they will hold.
	- Pseudocode for your main function, outlining the general flow of your program.
2. At least two CSV files containing initialization data. You are free to decide the structure and fields within these files, but they should cover the following information:
	- **User Information:** This file should include data about both event organizers and attendees.
	- **Event/Sales Information:** This should include historical data for events, ticket types, pricing, attendee information, and organizer information. This file will support features where organizers review historical data to determine ticket pricing or plan future events. Note that you do not need to normalize the data.
3. **Code Skeleton for Classes:** Provide a code skeleton that defines the classes, methods, and data members you've designed for the system. This should be similar to the class structure provided in HW1, where the basic class declarations and method prototypes are outlined, but without the full implementation. Make sure that the skeleton reflects the structure and relationships between classes as described in your design document.

---


## Full Application (Deliverable 2) <a name="deliverable_2"></a>

Implement the rest of your program based on the design you have created for deliverable 1. This includes completing the MVP and advanced features. Once you have finished implementing your design, you will need to schedule an interview grading session. Interview slots for grading will be available starting November 3rd on Canvas.

Thorough testing is important to make sure everything works correctly once all classes and methods are integrated. It is up to you whether you want to use the Catch testing framework or any other testing tool, but you must test the application thoroughly to verify that all classes, methods, and interactions work as expected. Pay special attention to edge cases, especially when multiple components interact, such as ticket purchases, event creation, and payment processing.



### Program Flow:

1. **Initialize Application**  
   - Load user and event data from CSV files.
   - Set up initial system state with data on users, events, and transactions.
2. **User Role Selection**  
   - Prompt the user to choose a role: **Organizer** or **Attendee**.
3. **Account Management**  
   - Allow the user to either log in to an existing account or create a new account.
4. **For Organizers:**
   - **Create Event**: Organizers can create new events and define ticket types and prices.
     - They can also view historical pricing and sales data of similar past events.
   - **Manage Account Balance**: Organizers can check their balance from ticket sales.
   - **Update User Information**: Organizers can update their personal information.
   - **Event Overview**: Organizers can view events that are:
     - Upcoming
     - Sold out
     - Past events with sales history
   - **Manage Ticket Sales**:
     - Open or close ticket sales for their events.
   - **View Sales History**: Organizers can view detailed transaction history for their events.
5. **For Attendees:**
   - **View Available Events**: Attendees can view a list of available events they can attend.
   - **Purchase Tickets**: Attendees can purchase tickets for any event, provided they meet the criteria (sales active, tickets available, and enough balance).
   - **Check Account Balance**: Attendees can check their account balance to ensure they can afford tickets.
   - **Update User Information**: Attendees can update their personal information.
   - **Event Overview**: Attendees can view the events they’ve purchased tickets for and the events they are attending.
   - **View Event History**: Attendees can view a history of the events they have attended.
6. **EventManager Class**  
   - This class will act as a `Singleton`, responsible for tracking all:
     - Users
     - Events (active and completed)
     - Sales and transaction history.
   - It will control the overall flow of the program and user interactions.


---

## Style and Comments <a name="style-and-comments"></a>

* All files and functions must include comments.
  - Your main file comment in test.cpp should include your name and clear instructions on how to run your program.
  - Function comments should describe how to use the function.
  - Use inline comments to clarify any complex or non-obvious sections of logic.
* Use meaningful variable names and make sure your code is easily readable.
* Refer to the style guide in the Course Resources page on Canvas.
* Do not write redundant code - you should use loops, conditionals, and helper functions to avoid copy+pasting code. If you notice repeated code, pause and redesign your implementation.

---
### Resources <a name="resources"></a>

* Files: https://www.tutorialspoint.com/cplusplus/cpp_files_streams
* Maps: https://www.cplusplus.com/reference/map/map/map/
* Pairs: https://www.cplusplus.com/reference/utility/pair/
* Sets: https://www.cplusplus.com/reference/set/set/
* Inheritance: https://www.programiz.com/cpp-programming/inheritance
* Static: https://www.tutorialspoint.com/static-keyword-in-cplusplus
* Design Patterns: https://refactoring.guru/design-patterns


---

## Grading Rubric <a name="rubric"></a>

| **Criteria**                | **Description**                              | **Points** |
| --------------------------- | -------------------------------------------- | ---------- |
| Class Design | Well-structured class hierarchy with appropriate inheritance and design patterns.  | 20  |
| Event and Sales Logic | Correct implementation of basic functionality for MVP.  | 35  |
| Advanced Features | Successful implementation of ticket hold, purchase check and transaction history. | 20  |
| Testing | Comprehensive testing of all required methods across different scenarios.  | 10  |
| CSVs | Correct loading and usage of user and event data from CSV files.  | 10  |
| Style and Comments | Proper use of consistent coding style, good commenting practices, and clear function/file comments. | 5  |
| Extra Credit | Variable depending on quality and efficiency of implementation. | 10 |

---



