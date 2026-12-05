/*
 * Team members:
 * Abdulmonim Farrag - 20256088
 * Toqa Tamer Galal - 20256009
 * Fatema Mohamed Ali - 20255086
 * Nour Ahmed Nabil - 20257005
 * Aysha Abdelrahman Ahmed - 20255043
 */
#include "Team.h"
#include "Captain.h"

using namespace std;

// Start with an empty roster and the minimum team size.
Team::Team() : Team(0, "", nullptr, 5) {}

// Store the captain first. The controller sets the captain's team after creation.
Team::Team(int teamId, const string& teamName, Captain* captain, int maxSize)
    : teamId(teamId), teamName(teamName), captain(captain), maxSize(maxSize),
      members(new Player*[2]), memberCount(0), memberCapacity(2) {
    if (captain != nullptr) {
        members[0] = captain;
        memberCount = 1;
    }
}

// Copy the storage and preserve the non-owning pointers.
Team::Team(const Team& other)
    : teamId(other.teamId), teamName(other.teamName), captain(other.captain),
      maxSize(other.maxSize), members(new Player*[other.memberCapacity]),
      memberCount(other.memberCount), memberCapacity(other.memberCapacity) {
    for (int index = 0; index < memberCount; ++index) {
        members[index] = other.members[index];
    }
}

// Prepare a complete copy before replacing the existing state.
Team& Team::operator=(const Team& other) {
    if (this == &other) return *this;
    // Copy the other roster before replacing this one.
    Team copy(other);
    // Free the old array and take ownership of the copied array.
    teamName.swap(copy.teamName);
    delete[] members;
    members = copy.members;
    copy.members = nullptr;
    teamId = copy.teamId;
    captain = copy.captain;
    maxSize = copy.maxSize;
    memberCount = copy.memberCount;
    memberCapacity = copy.memberCapacity;
    return *this;
}

// Free the array. The controller owns the player objects.
Team::~Team() { delete[] members; }

// Grow the array before adding the new pointer.
bool Team::addMember(Player* player) {
    if (player == nullptr || isFull() || isMember(player)) return false;
    // Double the array capacity and copy the existing pointers.
    if (memberCount == memberCapacity) {
        const int newCapacity = memberCapacity * 2;
        Player** expanded = new Player*[newCapacity];
        for (int index = 0; index < memberCount; ++index) {
            expanded[index] = members[index];
        }
        delete[] members;
        members = expanded;
        memberCapacity = newCapacity;
    }
    // Add the player after the current members.
    members[memberCount] = player;
    ++memberCount;
    return true;
}

// Preserve member order and prevent removal of the captain.
bool Team::removeMember(Player* player) {
    if (player == nullptr || player == captain) return false;
    for (int index = 0; index < memberCount; ++index) {
        if (members[index] != player) continue;
        // Shift the later members left to fill the empty place.
        for (int next = index + 1; next < memberCount; ++next) {
            members[next - 1] = members[next];
        }
        --memberCount;
        members[memberCount] = nullptr;
        return true;
    }
    return false;
}

// Update the reverse link only after successfully adding an unattached player.
Team& Team::operator+=(Player* player) {
    if (player != nullptr && !player->hasTeam() && addMember(player)) {
        player->joinTeam(this);
    }
    return *this;
}

// A copy of the pointer array must not clear a link to the original team.
Team& Team::operator-=(Player* player) {
    if (removeMember(player) && player->getCurrentTeam() == this) {
        player->leaveTeam();
    }
    return *this;
}

// Search the roster for the given player pointer.
bool Team::isMember(const Player* player) const {
    for (int index = 0; index < memberCount; ++index) {
        if (members[index] == player) return true;
    }
    return false;
}

// Check the index before accessing the roster.
Player* Team::getMember(int index) const {
    return index >= 0 && index < memberCount ? members[index] : nullptr;
}

// Print the roster in the order that players joined.
ostream& operator<<(ostream& out, const Team& team) {
    out << team.teamId << " | " << team.teamName << " | Captain: "
        << (team.captain ? team.captain->getName() : "None")
        << " | Members: " << team.memberCount << '/' << team.maxSize;
    // Print the member names in their original order.
    for (int index = 0; index < team.memberCount; ++index) {
        out << (index == 0 ? " | " : ", ") << team.members[index]->getName();
    }
    return out;
}
