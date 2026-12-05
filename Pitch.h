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

// A football pitch in the booking catalogue.
class Pitch {
private:
    int pitchId;
    std::string name;
    std::string area;
    PitchSize size;
    double pricePerHour;

public:
    Pitch();
    Pitch(int pitchId, const std::string& name, const std::string& area, PitchSize size, double pricePerHour);
    void displayPitch() const;
    int getPitchId() const { return pitchId; }
    const std::string& getName() const { return name; }
    const std::string& getArea() const { return area; }
    PitchSize getSize() const { return size; }
    double getPricePerHour() const { return pricePerHour; }
    void setName(const std::string& value) { name = value; }
    void setArea(const std::string& value) { area = value; }
    void setSize(PitchSize value) { size = value; }
    void setPricePerHour(double value) { pricePerHour = value; }
};
