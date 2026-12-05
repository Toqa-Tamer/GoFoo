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

class Player;
class Pitch;
class Team;
class Booking;
class TimeSlot;

// Owns the application data and coordinates validation, updates and the menu.
class GoFooSystem {
private:
    // The controller owns these arrays and their objects.
    Player** players;
    Pitch** pitches;
    Team** teams;
    Booking** bookings;
    int playerCount;
    int pitchCount;
    int teamCount;
    int bookingCount;
    // Keep a separate ID sequence for each type of record.
    int nextPlayerId;
    int nextPitchId;
    int nextTeamId;
    int nextBookingId;

    void releaseStorage();

public:
    GoFooSystem();
    explicit GoFooSystem(const std::string& firstPitchName);
    GoFooSystem(const GoFooSystem&) = delete;
    GoFooSystem& operator=(const GoFooSystem&) = delete;
    ~GoFooSystem();

    Player* findPlayer(int id) const;
    Pitch* findPitch(int id) const;
    Team* findTeam(int id) const;
    Booking* findBooking(int id) const;
    bool isSlotAvailable(const Pitch* pitch, const TimeSlot& slot) const;
    void registerPlayer();
    void createTeam();
    void joinTeam();
    void leaveTeam();
    void bookHour();
    void cancelBooking();
    void viewPitches() const;
    void viewAllTeams() const;
    void viewBookings() const;
    void displayAllUsers() const;
    void run();
};
