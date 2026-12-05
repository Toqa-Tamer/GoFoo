/*
 * Team members:
 * Abdulmonim Farrag - 20256088
 * Toqa Tamer Galal - 20256009
 * Fatema Mohamed Ali - 20255086
 * Nour Ahmed Nabil - 20257005
 * Aysha Abdelrahman Ahmed - 20255043
 */
#pragma once
#include "Player.h"

// A player who can book a pitch for the team they lead.
class Captain : public Player {
private:
    int bookingsMade;

public:
    Captain();
    Captain(int userId, const std::string& name, const std::string& area, PlayerPosition position);
    explicit Captain(const Player& player);
    Captain(const Player& player, int bookingsMade);
    void displayInfo() const override;
    std::string getRole() const override { return "Captain"; }
    bool canBookPitch() const override { return true; }
    void addBookingMade() { ++bookingsMade; }
    int getBookingsMade() const { return bookingsMade; }
};
