# Low-Level Design

This folder contains object-oriented low-level design exercises implemented in C++.

## Designs

### 1. Parking Lot

The first design in this repository is a parking-lot system. It demonstrates:

- Vehicle entry and exit through gates
- Floor and parking-spot management
- VIP-reserved spot allocation
- Ticket lifecycle management
- Pluggable pricing and payment strategies
- Thread-safe spot and ticket handling

Start here:

- [Parking Lot README](ParkingLot/README.md)
- [Parking Lot source](ParkingLot/main.cpp)
- [Parking Lot class diagram](ParkingLot/LLD%20Diagram.png)

### 2. Splitwise

This design models a group expense-sharing system. It includes:

- Users, groups, and group expenses
- Expense splits assigned to users
- Equal, exact-amount, and percentage split types
- Strategy classes for validating and calculating splits

Start here:

- [Splitwise user model](SplitWIse/models/User.h)
- [Splitwise group model](SplitWIse/models/Group.h)
- [Splitwise expense model](SplitWIse/models/Expense.h)
- [Splitwise split strategies](SplitWIse/Strategys/ISplitStrategy.h)
- [Splitwise class diagram](SplitWIse/splitwiseLLD.png)

## Build and Run

From the `ParkingLot` directory:

```powershell
g++ -std=c++17 -Wall -Wextra main.cpp -o parking_lot.exe
.\parking_lot.exe
```

Each design may have its own README with detailed architecture, design decisions, and execution instructions.
