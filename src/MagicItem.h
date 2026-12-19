#pragma once
#include "Item.h"

class MagicItem final : public Item
{
    int magicPower;
    std::string effect;

  public:
    MagicItem(std::string name, std::string info, int value, std::string effect, int power = 0);
    void use(Player &player) const override;
    std::string showInfo() const override;
};

const Item &item(Kind kind);
