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

### 3. URL Shortener

This design shortens and resolves URLs. It demonstrates:

- Base62 short-key generation through a pluggable strategy
- Custom aliases and duplicate URL lookup
- Optional link expiration using a TTL
- URL resolution with click-count tracking

Start here:

- [URL Shortener entry point](URL_Shortener/main.cpp)
- [URL Shortener service](URL_Shortener/service/URLSERVICE.cpp)
- [URL mapping model](URL_Shortener/models/URL_Mapper.cpp)
- [Key-generation strategy](URL_Shortener/strategy/IKeyGenerationStrategy.cpp)
- [URL Shortener class diagram](URL_Shortener/URLSHORTENER.png)

### 4. BookMyShow

This design models movie ticket bookings. It demonstrates:

- Shows, screens, seat types, users, and bookings
- Seat-type pricing and discount strategies
- Temporary seat locks with expiry
- Payment strategy with UPI provider examples
- Per-show synchronization for overlapping booking attempts

Start here:

- [BookMyShow README](BookMyShow/README.md)
- [BookMyShow entry point](BookMyShow/main.cpp)
- [Booking service](BookMyShow/services/BookMyShowService.h)
- [Show seat state](BookMyShow/models/ShowSeat.h)
- [Payment strategies](BookMyShow/strategies/IPaymentStrategy.h)

## Build and Run

Each design has its own build instructions in its directory README. For BookMyShow, see [BookMyShow build and run](BookMyShow/README.md#build-and-run).
