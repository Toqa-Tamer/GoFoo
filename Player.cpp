/*
 * Team members:
 * Abdulmonim Farrag - 20256088
 * Toqa Tamer Galal - 20256009
 * Fatema Mohamed Ali - 20255086
 * Nour Ahmed Nabil - 20257005
 * Aysha Abdelrahman Ahmed - 20255043
 */
#include "Player.h"
#include "Team.h"
#include <iostream>

using namespace std;

// Start with a default position and no team.
Player::Player() : Player(0, "", "", PlayerPosition::GOALKEEPER) {}

// Store the registration details and start with zero matches.
Player::Player(int userId, const string& name, const string& area, PlayerPosition position)
    : User(userId, name, area), position(position), currentTeam(nullptr), matchesBooked(0) {}

// Print the fields shared by players and captains.
void Player::displayPlayerFields() const {
    cout << userId << " | " << name << " | " << area << " | " << getRole()
              << " | " << playerPositionToString(position) << " | "
              << (hasTeam() ? currentTeam->getTeamName() : "No team")
              << " | Matches booked: " << matchesBooked;
}

// Print the player's details on one line.
void Player::displayInfo() const {
    displayPlayerFields();
    cout << '\n';
}
