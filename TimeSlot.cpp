/*
 * Team members:
 * Abdulmonim Farrag - 20256088
 * Toqa Tamer Galal - 20256009
 * Fatema Mohamed Ali - 20255086
 * Nour Ahmed Nabil - 20257005
 * Aysha Abdelrahman Ahmed - 20255043
 */
#include "TimeSlot.h"

using namespace std;

// Use the first valid day and hour as defaults.
TimeSlot::TimeSlot() : TimeSlot(Weekday::SATURDAY, 8) {}

// Store the start of the one-hour slot.
TimeSlot::TimeSlot(Weekday day, int hour) : day(day), hour(hour) {}

// Validate both parts, including values made from rejected menu numbers.
bool TimeSlot::isValid() const {
    return day >= Weekday::SATURDAY && day <= Weekday::FRIDAY && hour >= 8 && hour <= 23;
}

// Both the day and starting hour must match.
bool TimeSlot::operator==(const TimeSlot& other) const {
    return day == other.day && hour == other.hour;
}

// Use a 24-hour clock with a leading zero when needed.
string TimeSlot::toString() const {
    return weekdayToString(day) + (hour < 10 ? " 0" : " ") + to_string(hour) + ":00";
}
