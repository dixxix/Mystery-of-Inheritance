#pragma once
#include "Character.h"

class NPC : public Character
{
    std::string dialogue, quest;

  public:
    NPC(std::string name, std::string role, std::string line, std::string task = "");
    std::string interact() const override;
    std::string showInfo() const override;
    const std::string &giveQuest() const
    {
        return quest;
    }
};
