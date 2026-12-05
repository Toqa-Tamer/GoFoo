/*
 * Team members:
 * Abdulmonim Farrag - 20256088
 * Toqa Tamer Galal - 20256009
 * Fatema Mohamed Ali - 20255086
 * Nour Ahmed Nabil - 20257005
 * Aysha Abdelrahman Ahmed - 20255043
 */
#pragma once
#include "Enums.h"

// Value representing the start of a one-hour booking.
class TimeSlot {
private:
    Weekday day;
    int hour;

public:
    TimeSlot();
    TimeSlot(Weekday day, int hour);
    bool isValid() const;
    bool operator==(const TimeSlot& other) const;
    std::string toString() const;
    Weekday getDay() const { return day; }
    int getHour() const { return hour; }
    void setDay(Weekday value) { day = value; }
    void setHour(int value) { hour = value; }
};
