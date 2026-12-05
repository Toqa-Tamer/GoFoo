/*
 * Team members:
 * Abdulmonim Farrag - 20256088
 * Toqa Tamer Galal - 20256009
 * Fatema Mohamed Ali - 20255086
 * Nour Ahmed Nabil - 20257005
 * Aysha Abdelrahman Ahmed - 20255043
 */
#include "User.h"

using namespace std;

// Number of user objects currently in memory.
int User::totalUsers = 0;

// Start with an empty user record.
User::User() : User(0, "", "") {}

// Count a user after its data has been initialized.
User::User(int userId, const string& name, const string& area)
    : userId(userId), name(name), area(area) {
    ++totalUsers;
}

// A copied user also counts as a new object.
User::User(const User& other) : User(other.userId, other.name, other.area) {}

// Update the counter when this user is destroyed.
User::~User() { --totalUsers; }
