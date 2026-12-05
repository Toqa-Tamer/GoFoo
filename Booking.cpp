/*
 * Team members:
 * Abdulmonim Farrag - 20256088
 * Toqa Tamer Galal - 20256009
 * Fatema Mohamed Ali - 20255086
 * Nour Ahmed Nabil - 20257005
 * Aysha Abdelrahman Ahmed - 20255043
 */
#include "Booking.h"
#include "Pitch.h"
#include "Team.h"
#include <iomanip>

using namespace std;

// Number of booking objects currently in memory.
int Booking::totalBookings = 0;

// Create an empty booking record.
Booking::Booking() : Booking(0, nullptr, nullptr, TimeSlot()) {}

// Every new reservation starts confirmed.
Booking::Booking(int bookingId, Team* team, Pitch* pitch, const TimeSlot& slot)
    : bookingId(bookingId), team(team), pitch(pitch), slot(slot), status(BookingStatus::CONFIRMED) {
    ++totalBookings;
}

// Copy the booking details and keep the original status.
Booking::Booking(const Booking& other)
    : Booking(other.bookingId, other.team, other.pitch, other.slot) {
    status = other.status;
}

// Update the counter when a booking object is destroyed.
Booking::~Booking() { --totalBookings; }

// A one-hour booking costs one hourly rate.
double Booking::calculateTotalCost() const {
    return pitch == nullptr ? 0.0 : pitch->getPricePerHour();
}

// Divide by the current roster size, falling back to the full price for an empty roster.
double Booking::calculateCostPerPlayer() const {
    const int count = team == nullptr ? 0 : team->getMemberCount();
    const double total = calculateTotalCost();
    return count == 0 ? total : total / count;
}

// Compare the pitch and time slot.
bool Booking::operator==(const Booking& other) const {
    return pitch == other.pitch && slot == other.slot;
}

// Compare how much one player pays for each booking.
bool Booking::operator>(const Booking& other) const {
    return calculateCostPerPlayer() > other.calculateCostPerPlayer();
}

// Display currency with two decimal places and restore the stream format.
ostream& operator<<(ostream& out, const Booking& booking) {
    const auto flags = out.flags();
    const auto precision = out.precision();
    out << booking.bookingId << " | " << (booking.team ? booking.team->getTeamName() : "No team")
        << " | " << (booking.pitch ? booking.pitch->getName() : "No pitch")
        << " | " << booking.slot.toString() << " | " << fixed << setprecision(2)
        << booking.calculateTotalCost() << " EGP total | "
        << booking.calculateCostPerPlayer() << " EGP/player | " << bookingStatusToString(booking.status);
    // Restore the caller's number format.
    out.flags(flags);
    out.precision(precision);
    return out;
}
