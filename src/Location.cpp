#include "Location.h"
#include <stdexcept>

Location::Location(std::string n, std::string d, bool lock) : name(n), description(d), locked(lock)
{
}

void Location::addCharacter(const NPC *character)
{
    if (!character)
        throw std::invalid_argument("Не задан персонаж");
    if (count >= 4)
        throw std::out_of_range("Все места заняты");
    characters[count++] = character;
}

const NPC &Location::explore(int index) const
{
    if (index < 0 || index >= count)
        throw std::out_of_range("Персонажа здесь нет");
    return *characters[index];
}
