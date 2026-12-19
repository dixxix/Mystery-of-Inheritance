#include "Character.h"
#include <stdexcept>

Character::Character(std::string n, std::string d) : name(n), description(d)
{
    if (name.empty() || description.empty())
        throw std::invalid_argument("Нет данных персонажа");
}

std::string Character::showInfo() const
{
    return name + " — " + description;
}
