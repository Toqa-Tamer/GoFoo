/*
 * Team members:
 * Abdulmonim Farrag - 20256088
 * Toqa Tamer Galal - 20256009
 * Fatema Mohamed Ali - 20255086
 * Nour Ahmed Nabil - 20257005
 * Aysha Abdelrahman Ahmed - 20255043
 */
#include "Pitch.h"
#include <iomanip>
#include <iostream>

using namespace std;

// Start with an empty pitch entry.
Pitch::Pitch() : Pitch(0, "", "", PitchSize::FIVE, 0) {}

// Store the pitch details and its hourly rate.
Pitch::Pitch(int pitchId, const string& name, const string& area, PitchSize size, double pricePerHour)
    : pitchId(pitchId), name(name), area(area), size(size), pricePerHour(pricePerHour) {}

// Show the current catalogue rate without changing the caller's stream format.
void Pitch::displayPitch() const {
    const auto flags = cout.flags();
    const auto precision = cout.precision();
    cout << pitchId << " | " << name << " | " << area << " | " << pitchSizeToString(size)
              << " | " << fixed << setprecision(2) << pricePerHour << " EGP/hour\n";
    // Restore the number format after printing the price.
    cout.flags(flags);
    cout.precision(precision);
}
