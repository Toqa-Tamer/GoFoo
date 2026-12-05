/*
 * Team members:
 * Abdulmonim Farrag - 20256088
 * Toqa Tamer Galal - 20256009
 * Fatema Mohamed Ali - 20255086
 * Nour Ahmed Nabil - 20257005
 * Aysha Abdelrahman Ahmed - 20255043
 */
#include "Captain.h"
#include <iostream>

using namespace std;

// Start with zero bookings made.
Captain::Captain() : Player(), bookingsMade(0) {}

// Create a captain from the registration details.
Captain::Captain(int userId, const string& name, const string& area, PlayerPosition position)
    : Player(userId, name, area, position), bookingsMade(0) {}

// Convert an existing player with zero bookings made.
Captain::Captain(const Player& player) : Captain(player, 0) {}

// Copy player data and initialize the captain-specific booking count.
Captain::Captain(const Player& player, int bookingsMade)
    : Player(player), bookingsMade(bookingsMade) {}

// Print the player details and the captain's booking count.
void Captain::displayInfo() const {
    displayPlayerFields();
    cout << " | Bookings made: " << bookingsMade << '\n';
}
