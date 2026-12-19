#include "NPC.h"
#include <stdexcept>

NPC::NPC(std::string n, std::string role, std::string line, std::string task)
    : Character(n, role), dialogue(line), quest(task)
{
    if (line.empty())
        throw std::invalid_argument("Нет реплики");
}

std::string NPC::interact() const
{
    return dialogue;
}
std::string NPC::showInfo() const
{
    return Character::showInfo() + ". " + dialogue;
}
