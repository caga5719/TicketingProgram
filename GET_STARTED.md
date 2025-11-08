## Event Types
1. **Music**: Pop, Rock, Jazz
2. **Sports**: Baseball, Football, Basketball
3. **Theatre**: Comedy, Drama, Musical
4. **Convention**: Comics, Coins, Technology
5. **Workshop**: Cars, Airplanes, Photography

## NAVIGATE TO THE STARTER CODE FOLDER
```bash
cd Deliverable2
```

## Compilation and Running

### Compile the program:
```bash
make
```

### Run the program:
```bash
./eventpass
```

### Compile the program and corresponding tests:
```bash
make build-all
```

### Run corresponding tests:
```bash
make run-tests
```
or 

```bash
make test-verbose
```
or 

```bash
./.test <"[testcase tag]"> -s
```
or

```bash
./.test <"testcase name"> -s
```

### Clean build files:
```bash
make clean
```

## How to Use

### Main Menu Options:
1. **Login as Organizer** - Access organizer features
2. **Login as Attendee** - Access attendee features
3. **Create Organizer Account** - Register as an organizer
4. **Create Attendee Account** - Register as an attendee
5. **View All Events** - Browse available events
0. **Exit** - Quit the application

### Sample Accounts (from users.csv):

**Organizers:**
- Username: `org1`, Password: `pass123`, Balance: $5000

**Attendees:**
- Username: `att1`, Password: `pass111`, Balance: $1000

### Organizer Features:
1. **Create New Event** - Set up events with pricing and inventory
2. **View My Events** - See all events you've created
3. **Open Event Sales** - Activate ticket sales
4. **Close Event Sales** - Stop ticket sales
5. **View Sales Data** - Check revenue and tickets sold
6. **View Transaction History** - Review all transactions
7. **View Historical Pricing** - Analyze past event pricing
8. **Check Account Balance** - View your current balance
9. **Update Password** - Change your password
0. **Logout**

### Attendee Features:
1. **View Available Events** - Browse events with open sales
2. **Hold Tickets** - Reserve tickets for 15 minutes
3. **Complete Purchase** - Buy held tickets
4. **View My Tickets** - See purchased tickets
5. **View Event History** - Review past events
6. **Check Account Balance** - View your current balance
7. **Update Password** - Change your password
0. **Logout**

## Purchasing Workflow (Advanced Feature)

### Step 1: Hold Tickets
```
1. Browse available events
2. Select event ID and quantity
3. Tickets are held for 15 minutes
```

### Step 2: Complete Purchase
```
1. Enter event ID of held tickets
2. System checks:
   - Tickets still held (not expired)
   - Sufficient balance
3. If successful:
   - Tickets deducted from inventory
   - Attendee charged (price + 10% fee)
   - Organizer credited (price - 5% fee)
   - Transaction recorded
```

### Transaction Status Types:
- **Success** - Purchase completed
- **Fail: Timeout** - Hold expired before purchase
- **Fail: Insufficient Funds** - Not enough balance
- **Fail: Ticket Not Held** - Tickets not held or already released

## Testing Scenarios

### Test 1: Basic Event Creation and Purchase
1. Login as `org1` (password: `pass123`)
2. Create a new Music/Pop event
3. Logout
4. Login as `att1` (password: `pass111`)
5. View available events
6. Hold tickets for the new event
7. Complete purchase

### Test 2: Timeout Feature
1. Login as attendee
2. Hold tickets for an event
3. Wait 15+ minutes (or modify HOLD_TIMEOUT_SECONDS_ for testing) - made the hold time 10 seconds for quick testing
4. Try to purchase - should fail with timeout

### Test 3: Insufficient Funds
1. Create attendee with low balance ($10)
2. Try to purchase expensive tickets
3. Should fail with insufficient funds

### Test 4: Transaction History
1. Login as organizer
2. View transaction history
3. Should see all successful and failed transactions


### Things to note: 

1. Was unable to implement historical pricing functionality for Organizers (Option 7. View Historical Pricing)
2. Was unable to display historical pricing display for Organziers
### **Please do not try and use the options above when using this app**
