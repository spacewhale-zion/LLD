# BookMyShow

A console-based C++ low-level design for movie ticket booking. The example models a city, theater, screen, seats, movie, show, users, bookings, and payments.

## Features

- Seat prices based on seat type: Silver, Gold, and Platinum
- Flat and percentage discount strategies
- Per-show seat availability and booking state
- Temporary seat locks with expiry
- Payment strategies and UPI provider examples (Paytm, PhonePe, and GPay)
- Per-show synchronization to prevent two bookings from claiming the same seat

## Booking flow

1. `addShow` creates show-specific seat records and calculates their prices.
2. `createBooking` checks every requested seat, locks all seats together, and creates a booking with the selected discount.
3. `confirmPayment` checks that the booking still owns unexpired locks, processes payment, and marks the seats booked. Expired locks make the booking expire and free the seats.

## Main components

| Area | Files | Responsibility |
| --- | --- | --- |
| Models | `models/City.h`, `Theater.h`, `Screen.h`, `Seat.h`, `Movie.h`, `Show.h` | Catalog and venue data |
| Booking state | `models/ShowSeat.h`, `Booking.h`, `Payment.h` | Per-show seat state, booking lifecycle, and payment record |
| Strategies | `strategies/IPricingStrategy.h`, `IDiscountStrategy.h`, `IPaymentStrategy.h` | Pricing, discounts, and payment behavior |
| Service | `services/BookMyShowService.h` | Show setup, seat selection, locking, and payment confirmation |
| Demo | `main.cpp` | Overlapping-seat refusal and lock-expiry scenarios |

## Build and run

From this directory, using MinGW on Windows:

```powershell
g++ -std=c++14 main.cpp -o bookmyshow.exe
.\bookmyshow.exe
```

The service uses Windows `CRITICAL_SECTION` for synchronization, and the demo uses `Sleep` for the lock-expiry delay. Build it with a Windows compiler and runtime.

The demo first makes two overlapping booking attempts; the second request is refused because one of its seats is already locked. It then lets a lock expire and confirms that another user can book the released seat.
