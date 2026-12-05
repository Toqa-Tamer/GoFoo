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

// Abstract identity shared by players and captains.
class User {
protected:
    int userId;
    std::string name;
    std::string area;
    static int totalUsers;

public:
    User();
    User(int userId, const std::string& name, const std::string& area);
    User(const User& other);
    virtual ~User();
    // Each concrete user type supplies its display and role.
    virtual void displayInfo() const = 0;
    virtual std::string getRole() const = 0;
    int getUserId() const { return userId; }
    const std::string& getName() const { return name; }
    const std::string& getArea() const { return area; }
    void setName(const std::string& value) { name = value; }
    void setArea(const std::string& value) { area = value; }
    static int getTotalUsers() { return totalUsers; }
};
