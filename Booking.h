/*
 * Team members:
 * Abdulmonim Farrag - 20256088
 * Toqa Tamer Galal - 20256009
 * Fatema Mohamed Ali - 20255086
 * Nour Ahmed Nabil - 20257005
 * Aysha Abdelrahman Ahmed - 20255043
 */
#pragma once
#include "TimeSlot.h"
#include <iostream>

class Team;
class Pitch;

// A reservation with its own TimeSlot and borrowed Team and Pitch pointers.
class Booking {
private:
    int bookingId;
    // Borrow the team and pitch, and store the time slot by value.
    Team* team;
    Pitch* pitch;
    TimeSlot slot;
    BookingStatus status;
    static int totalBookings;

public:
    Booking();
    Booking(int bookingId, Team* team, Pitch* pitch, const TimeSlot& slot);
    Booking(const Booking& other);
    ~Booking();
    double calculateTotalCost() const;
    double calculateCostPerPlayer() const;
    // Keep the booking record and change its status.
    void cancel() { status = BookingStatus::CANCELLED; }
    bool operator==(const Booking& other) const;
    bool operator>(const Booking& other) const;
    friend std::ostream& operator<<(std::ostream& out, const Booking& booking);
    int getBookingId() const { return bookingId; }
    Team* getTeam() const { return team; }
    Pitch* getPitch() const { return pitch; }
    const TimeSlot& getSlot() const { return slot; }
    BookingStatus getStatus() const { return status; }
    static int getTotalBookings() { return totalBookings; }
};
