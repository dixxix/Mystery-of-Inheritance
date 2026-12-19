#pragma once
#include "NPC.h"

enum Place
{
    Shop,
    Store,
    Forest,
    Workshop,
    Secret,
    PlaceCount
};

class Location
{
    std::string name, description;
    bool locked;
    const NPC *characters[4]{};
    int count = 0;

  public:
    Location(std::string name, std::string description, bool locked = false);
    const std::string &title() const
    {
        return name;
    }
    const std::string &showDescription() const
    {
        return description;
    }
    bool isLocked() const
    {
        return locked;
    }
    void unlock()
    {
        locked = false;
    }
    void addCharacter(const NPC *character);
    const NPC &explore(int index) const;
};
