/*
 * Team members:
 * Abdulmonim Farrag - 20256088
 * Toqa Tamer Galal - 20256009
 * Fatema Mohamed Ali - 20255086
 * Nour Ahmed Nabil - 20257005
 * Aysha Abdelrahman Ahmed - 20255043
 */
#pragma once
#include <iostream>
#include <string>

class Captain;
class Player;

// Owns its array and borrows the captain and member objects.
class Team {
private:
    int teamId;
    std::string teamName;
    Captain* captain;
    int maxSize;
    // Team owns the array and borrows the player objects.
    Player** members;
    int memberCount;
    int memberCapacity;

public:
    Team();
    Team(int teamId, const std::string& teamName, Captain* captain, int maxSize);
    Team(const Team& other);
    Team& operator=(const Team& other);
    ~Team();
    bool addMember(Player* player);
    bool removeMember(Player* player);
    Team& operator+=(Player* player);
    Team& operator-=(Player* player);
    friend std::ostream& operator<<(std::ostream& out, const Team& team);
    bool isFull() const { return memberCount >= maxSize; }
    bool isMember(const Player* player) const;
    int getTeamId() const { return teamId; }
    const std::string& getTeamName() const { return teamName; }
    void setTeamName(const std::string& value) { teamName = value; }
    Captain* getCaptain() const { return captain; }
    int getMaxSize() const { return maxSize; }
    int getMemberCount() const { return memberCount; }
    Player* getMember(int index) const;
};
