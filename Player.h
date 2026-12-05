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
#include "User.h"

class Team;

// A registered player with a non-owning link to their current team.
class Player : public User {
private:
    PlayerPosition position;
    // A null pointer means the player has no team.
    Team* currentTeam;
    int matchesBooked;

protected:
    void displayPlayerFields() const;

public:
    Player();
    Player(int userId, const std::string& name, const std::string& area, PlayerPosition position);
    void displayInfo() const override;
    std::string getRole() const override { return "Player"; }
    virtual bool canBookPitch() const { return false; }
    bool hasTeam() const { return currentTeam != nullptr; }
    void joinTeam(Team* team) { currentTeam = team; }
    void leaveTeam() { currentTeam = nullptr; }
    void addMatch() { ++matchesBooked; }
    PlayerPosition getPosition() const { return position; }
    void setPosition(PlayerPosition value) { position = value; }
    Team* getCurrentTeam() const { return currentTeam; }
    int getMatchesBooked() const { return matchesBooked; }
};
