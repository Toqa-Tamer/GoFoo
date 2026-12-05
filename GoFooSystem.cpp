/*
 * Team members:
 * Abdulmonim Farrag - 20256088
 * Toqa Tamer Galal - 20256009
 * Fatema Mohamed Ali - 20255086
 * Nour Ahmed Nabil - 20257005
 * Aysha Abdelrahman Ahmed - 20255043
 */
#include "GoFooSystem.h"
#include "Booking.h"
#include "Captain.h"
#include "Pitch.h"
#include "Team.h"
#include <iostream>

using namespace std;

namespace {
// Maximum number of records in each list.
const int playerLimit = 100;
const int pitchLimit = 50;
const int teamLimit = 100;
const int bookingLimit = 300;

// Read an integer and reject extra tokens on the same input line.
bool readInt(const char* prompt, int& value) {
    cout << prompt;
    // Clear bad input so the next choice can be read.
    if (!(cin >> value)) {
        if (!cin.eof()) {
            cin.clear();
            cin.ignore(10000, '\n');
        }
        value = 0;
        return false;
    }

    // Reject extra characters after the number, such as 2abc.
    string remainder;
    getline(cin, remainder);
    if (remainder.find_first_not_of(" \t\r") != string::npos) {
        value = 0;
        return false;
    }
    return true;
}

// Preserve internal spaces while trimming the edges of names and areas.
bool readText(const char* prompt, string& value) {
    cout << prompt;
    getline(cin, value);
    // Reject blank text and keep spaces inside names.
    const string::size_type first = value.find_first_not_of(" \t\r");
    if (first == string::npos) return false;
    value = value.substr(first, value.find_last_not_of(" \t\r") - first + 1);
    return true;
}

// Dispatch displayInfo through the abstract base.
void displayUser(const User* user) {
    user->displayInfo();
}
}

GoFooSystem::GoFooSystem() : GoFooSystem("Zamalek Five") {}

// Allocate the controller arrays and seed the normal session's pitch catalogue.
GoFooSystem::GoFooSystem(const string& firstPitchName)
    : players(nullptr), pitches(nullptr), teams(nullptr), bookings(nullptr),
      playerCount(0), pitchCount(0), teamCount(0), bookingCount(0),
      nextPlayerId(1), nextPitchId(1), nextTeamId(1), nextBookingId(1) {
    // Allocate the arrays before adding any pitches.
    try {
        players = new Player*[playerLimit];
        pitches = new Pitch*[pitchLimit];
        teams = new Team*[teamLimit];
        bookings = new Booking*[bookingLimit];
        // Add the four sample pitches with consecutive IDs.
        pitches[pitchCount] = new Pitch(nextPitchId, firstPitchName, "Zamalek", PitchSize::FIVE, 240);
        ++nextPitchId;
        ++pitchCount;
        pitches[pitchCount] = new Pitch(nextPitchId, "Nasr City Club", "Nasr City", PitchSize::ELEVEN, 550);
        ++nextPitchId;
        ++pitchCount;
        pitches[pitchCount] = new Pitch(nextPitchId, "Maadi Arena", "Maadi", PitchSize::SEVEN, 350);
        ++nextPitchId;
        ++pitchCount;
        pitches[pitchCount] = new Pitch(nextPitchId, "October Goals", "6th of October", PitchSize::FIVE, 300);
        ++nextPitchId;
        ++pitchCount;
    // Free everything created so far if setup fails.
    } catch (...) {
        releaseStorage();
        throw;
    }
}

GoFooSystem::~GoFooSystem() { releaseStorage(); }

// Destroy reservations and rosters before the objects they reference.
void GoFooSystem::releaseStorage() {
    for (int index = 0; index < bookingCount; ++index) delete bookings[index];
    for (int index = 0; index < teamCount; ++index) delete teams[index];
    for (int index = 0; index < playerCount; ++index) delete players[index];
    for (int index = 0; index < pitchCount; ++index) delete pitches[index];
    // Free the arrays after deleting the objects inside them.
    delete[] bookings;
    delete[] teams;
    delete[] players;
    delete[] pitches;
}

// Look up objects by their controller-assigned IDs.
Player* GoFooSystem::findPlayer(int id) const {
    for (int index = 0; index < playerCount; ++index) {
        if (players[index]->getUserId() == id) return players[index];
    }
    return nullptr;
}

Pitch* GoFooSystem::findPitch(int id) const {
    for (int index = 0; index < pitchCount; ++index) {
        if (pitches[index]->getPitchId() == id) return pitches[index];
    }
    return nullptr;
}

Team* GoFooSystem::findTeam(int id) const {
    for (int index = 0; index < teamCount; ++index) {
        if (teams[index]->getTeamId() == id) return teams[index];
    }
    return nullptr;
}

Booking* GoFooSystem::findBooking(int id) const {
    for (int index = 0; index < bookingCount; ++index) {
        if (bookings[index]->getBookingId() == id) return bookings[index];
    }
    return nullptr;
}

// Only a confirmed reservation blocks a pitch at the requested time.
bool GoFooSystem::isSlotAvailable(const Pitch* pitch, const TimeSlot& slot) const {
    for (int index = 0; index < bookingCount; ++index) {
        const Booking* booking = bookings[index];
        if (booking->getStatus() == BookingStatus::CONFIRMED &&
            booking->getPitch() == pitch && booking->getSlot() == slot) {
            return false;
        }
    }
    return true;
}

// Validate every registration field before assigning a new ID.
void GoFooSystem::registerPlayer() {
    // Check that the player list has an empty space.
    if (playerCount >= playerLimit) {
        cout << "The player list is full.\n";
        return;
    }
    // Read and validate the registration details.
    string name;
    string area;
    int positionNumber;
    int role;
    if (!readText("Full name: ", name) || !readText("Area: ", area) ||
        !readInt("Position (1 Goalkeeper, 2 Defender, 3 Midfielder, 4 Forward): ", positionNumber) ||
        positionNumber < 1 || positionNumber > 4 ||
        !readInt("Role (1 Player, 2 Captain): ", role) || role < 1 || role > 2) {
        cout << "Invalid registration details.\n";
        return;
    }
    // Create a player or captain according to the selected role.
    const PlayerPosition position = numberToPlayerPosition(positionNumber);
    Player* player;
    if (role == 2) {
        player = new Captain(nextPlayerId, name, area, position);
    } else {
        player = new Player(nextPlayerId, name, area, position);
    }
    // Save the new player and advance the ID counter.
    players[playerCount] = player;
    ++playerCount;
    cout << player->getRole() << " registered. ID: " << nextPlayerId << '\n';
    ++nextPlayerId;
}

// A captain can form a team only while unattached.
void GoFooSystem::createTeam() {
    // Check that the team list has an empty space.
    if (teamCount >= teamLimit) {
        cout << "The team list is full.\n";
        return;
    }
    int captainId;
    if (!readInt("Captain ID: ", captainId)) {
        cout << "Invalid captain ID.\n";
        return;
    }
    Player* player = findPlayer(captainId);
    if (player == nullptr) {
        cout << "Player not found.\n";
        return;
    }
    // Verify that the chosen player is a captain without a team.
    Captain* captain = dynamic_cast<Captain*>(player);
    if (captain == nullptr || captain->hasTeam()) {
        cout << "Only a captain without a team can create a team.\n";
        return;
    }
    // Read the team name and check the allowed size.
    string teamName;
    int maxSize;
    if (!readText("Team name: ", teamName) || !readInt("Maximum size (5-11): ", maxSize) ||
        maxSize < 5 || maxSize > 11) {
        cout << "Enter a team name and a maximum size from 5 to 11.\n";
        return;
    }
    // Save the team and link its captain to it.
    Team* team = new Team(nextTeamId, teamName, captain, maxSize);
    teams[teamCount] = team;
    ++teamCount;
    captain->joinTeam(team);
    cout << "Team created. ID: " << nextTeamId << '\n';
    ++nextTeamId;
}

// Validate the relationship before updating both sides through Team::operator+=.
void GoFooSystem::joinTeam() {
    // Read and look up the player and team IDs.
    int playerId;
    int teamId;
    if (!readInt("Player ID: ", playerId) || !readInt("Team ID: ", teamId)) {
        cout << "Invalid player or team ID.\n";
        return;
    }
    Player* player = findPlayer(playerId);
    Team* team = findTeam(teamId);
    if (player == nullptr || team == nullptr) {
        cout << "Player or team not found.\n";
        return;
    }
    // Check that the player is free to join and the team has room.
    if (player->hasTeam()) {
        cout << "This player already belongs to a team.\n";
        return;
    }
    if (team->isFull()) {
        cout << "This team is full.\n";
        return;
    }
    // Add the member and update the player's current team.
    *team += player;
    cout << player->getName() << " joined " << team->getTeamName() << ".\n";
}

// Check membership and captain status before removing a player.
void GoFooSystem::leaveTeam() {
    int playerId;
    if (!readInt("Player ID: ", playerId)) {
        cout << "Invalid player ID.\n";
        return;
    }
    Player* player = findPlayer(playerId);
    if (player == nullptr) {
        cout << "Player not found.\n";
        return;
    }
    Team* team = player->getCurrentTeam();
    // Check membership and prevent the captain from leaving.
    if (team == nullptr || !team->isMember(player)) {
        cout << "This player is not on a team.\n";
        return;
    }
    if (team->getCaptain() == player) {
        cout << "The captain cannot leave their own team.\n";
        return;
    }
    // Remove the member and clear the player's current team.
    *team -= player;
    cout << player->getName() << " left " << team->getTeamName() << ".\n";
}

// Create a confirmed reservation after all checks and count it once per member.
void GoFooSystem::bookHour() {
    // Check that there is room to save another booking.
    if (bookingCount >= bookingLimit) {
        cout << "The booking list is full.\n";
        return;
    }
    // Read and look up the captain and pitch IDs.
    int captainId;
    int pitchId;
    if (!readInt("Captain ID: ", captainId) || !readInt("Pitch ID: ", pitchId)) {
        cout << "Invalid captain or pitch ID.\n";
        return;
    }
    Player* player = findPlayer(captainId);
    Pitch* pitch = findPitch(pitchId);
    if (player == nullptr || pitch == nullptr) {
        cout << "Player or pitch not found.\n";
        return;
    }
    Team* team = player->getCurrentTeam();
    // Check that this player leads the team and has a teammate.
    if (!player->canBookPitch() || team == nullptr || team->getCaptain() != player) {
        cout << "Only the captain of a team can book for it.\n";
        return;
    }
    if (team->getMemberCount() < 2) {
        cout << "At least two team members are required.\n";
        return;
    }
    // Read a valid day and hour before checking availability.
    int day;
    int hour;
    if (!readInt("Day (1 Saturday, 2 Sunday, 3 Monday, 4 Tuesday, 5 Wednesday, 6 Thursday, 7 Friday): ", day) ||
        !readInt("Hour (8-23): ", hour)) {
        cout << "Invalid day or hour.\n";
        return;
    }
    const TimeSlot slot(numberToWeekday(day), hour);
    if (!slot.isValid()) {
        cout << "Choose a valid day and an hour from 8 to 23.\n";
        return;
    }
    // Reject a slot that already has a confirmed booking.
    if (!isSlotAvailable(pitch, slot)) {
        cout << "This pitch is already booked at that time.\n";
        return;
    }
    // Save the booking after all checks pass.
    Booking* booking = new Booking(nextBookingId, team, pitch, slot);
    bookings[bookingCount] = booking;
    ++bookingCount;
    ++nextBookingId;
    // Count the booking once for each member and once for the captain.
    for (int index = 0; index < team->getMemberCount(); ++index) {
        team->getMember(index)->addMatch();
    }
    team->getCaptain()->addBookingMade();
    cout << "Booking confirmed. " << *booking << '\n';
}

// Keep the record and release its slot by marking it cancelled.
void GoFooSystem::cancelBooking() {
    // Read and look up the captain and booking IDs.
    int captainId;
    int bookingId;
    if (!readInt("Captain ID: ", captainId) || !readInt("Booking ID: ", bookingId)) {
        cout << "Invalid captain or booking ID.\n";
        return;
    }
    Player* player = findPlayer(captainId);
    Booking* booking = findBooking(bookingId);
    if (player == nullptr || booking == nullptr) {
        cout << "Player or booking not found.\n";
        return;
    }
    // Check that the captain leads the team on this booking.
    if (!player->canBookPitch() || booking->getTeam()->getCaptain() != player) {
        cout << "Only this team's captain can cancel its booking.\n";
        return;
    }
    // Reject a request to cancel the same booking twice.
    if (booking->getStatus() != BookingStatus::CONFIRMED) {
        cout << "This booking has already been cancelled.\n";
        return;
    }
    // Keep the record and make the slot available again.
    booking->cancel();
    cout << "Booking cancelled.\n";
}

// List the catalogue and the current records in ID order.
void GoFooSystem::viewPitches() const {
    if (pitchCount == 0) cout << "No pitches.\n";
    for (int index = 0; index < pitchCount; ++index) pitches[index]->displayPitch();
}

// Print the teams and their rosters.
void GoFooSystem::viewAllTeams() const {
    if (teamCount == 0) cout << "No teams.\n";
    for (int index = 0; index < teamCount; ++index) cout << *teams[index] << '\n';
}

// Show confirmed and cancelled bookings.
void GoFooSystem::viewBookings() const {
    if (bookingCount == 0) cout << "No bookings.\n";
    for (int index = 0; index < bookingCount; ++index) cout << *bookings[index] << '\n';
}

// Use the base pointer to display each player's actual role.
void GoFooSystem::displayAllUsers() const {
    if (playerCount == 0) cout << "No players.\n";
    for (int index = 0; index < playerCount; ++index) displayUser(players[index]);
}

// Repeat the menu until the user exits or the input stream closes.
void GoFooSystem::run() {
    while (!cin.eof()) {
        // Show the menu before reading the next choice.
        cout << "\n=== GoFoo ===\n"
                  << "1. Register Player\n2. Create a Team\n3. Join a Team\n4. Leave a Team\n"
                  << "5. Book a Football Hour\n6. Cancel a Booking\n7. View Pitches\n"
                  << "8. View All Teams\n9. View Bookings\n10. View All Players\n11. Exit\n";
        // Exit cleanly if the input stream closes.
        int choice;
        readInt("Choice: ", choice);
        if (cin.eof() && choice == 0) return;
        // Run the action for the selected menu number.
        switch (choice) {
            case 1: registerPlayer(); break;
            case 2: createTeam(); break;
            case 3: joinTeam(); break;
            case 4: leaveTeam(); break;
            case 5: bookHour(); break;
            case 6: cancelBooking(); break;
            case 7: viewPitches(); break;
            case 8: viewAllTeams(); break;
            case 9: viewBookings(); break;
            case 10: displayAllUsers(); break;
            case 11: return;
            default: cout << "Invalid choice. Select a number from 1 to 11.\n";
        }
    }
}
