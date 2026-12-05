/*
 * Team members:
 * Abdulmonim Farrag - 20256088
 * Toqa Tamer Galal - 20256009
 * Fatema Mohamed Ali - 20255086
 * Nour Ahmed Nabil - 20257005
 * Aysha Abdelrahman Ahmed - 20255043
 */
#pragma once
#include <string>

enum class PitchSize { FIVE, SEVEN, ELEVEN };
enum class PlayerPosition { GOALKEEPER, DEFENDER, MIDFIELDER, FORWARD };
enum class Weekday { SATURDAY, SUNDAY, MONDAY, TUESDAY, WEDNESDAY, THURSDAY, FRIDAY };
enum class BookingStatus { CONFIRMED, CANCELLED };

// Convert a menu number to an enum. Invalid numbers produce an invalid enum value.
inline PitchSize numberToPitchSize(int number) {
    switch (number) {
        case 1: return PitchSize::FIVE;
        case 2: return PitchSize::SEVEN;
        case 3: return PitchSize::ELEVEN;
    }
    return static_cast<PitchSize>(-1);
}
inline PlayerPosition numberToPlayerPosition(int number) {
    switch (number) {
        case 1: return PlayerPosition::GOALKEEPER;
        case 2: return PlayerPosition::DEFENDER;
        case 3: return PlayerPosition::MIDFIELDER;
        case 4: return PlayerPosition::FORWARD;
    }
    return static_cast<PlayerPosition>(-1);
}
inline Weekday numberToWeekday(int number) {
    switch (number) {
        case 1: return Weekday::SATURDAY;
        case 2: return Weekday::SUNDAY;
        case 3: return Weekday::MONDAY;
        case 4: return Weekday::TUESDAY;
        case 5: return Weekday::WEDNESDAY;
        case 6: return Weekday::THURSDAY;
        case 7: return Weekday::FRIDAY;
    }
    return static_cast<Weekday>(-1);
}
inline BookingStatus numberToBookingStatus(int number) {
    switch (number) {
        case 1: return BookingStatus::CONFIRMED;
        case 2: return BookingStatus::CANCELLED;
    }
    return static_cast<BookingStatus>(-1);
}

// Convert enum values to printable labels, including invalid values.
inline std::string pitchSizeToString(PitchSize size) {
    switch (size) {
        case PitchSize::FIVE: return "5-a-side";
        case PitchSize::SEVEN: return "7-a-side";
        case PitchSize::ELEVEN: return "11-a-side";
    }
    return "Invalid size";
}
inline std::string playerPositionToString(PlayerPosition position) {
    switch (position) {
        case PlayerPosition::GOALKEEPER: return "Goalkeeper";
        case PlayerPosition::DEFENDER: return "Defender";
        case PlayerPosition::MIDFIELDER: return "Midfielder";
        case PlayerPosition::FORWARD: return "Forward";
    }
    return "Invalid position";
}
inline std::string weekdayToString(Weekday day) {
    switch (day) {
        case Weekday::SATURDAY: return "Saturday";
        case Weekday::SUNDAY: return "Sunday";
        case Weekday::MONDAY: return "Monday";
        case Weekday::TUESDAY: return "Tuesday";
        case Weekday::WEDNESDAY: return "Wednesday";
        case Weekday::THURSDAY: return "Thursday";
        case Weekday::FRIDAY: return "Friday";
    }
    return "Invalid day";
}
inline std::string bookingStatusToString(BookingStatus status) {
    switch (status) {
        case BookingStatus::CONFIRMED: return "Confirmed";
        case BookingStatus::CANCELLED: return "Cancelled";
    }
    return "Invalid status";
}
