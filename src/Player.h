#pragma once
#include "Character.h"
#include "Inventory.h"

class Player : public Character
{
    int health = 3, coins = 250;
    Inventory inventory;

  public:
    explicit Player(std::string name);
    std::string interact() const override;
    void takeDamage(int damage = 1);
    void heal(int amount);
    void earn(int amount);
    void pay(int amount);
    int lives() const
    {
        return health;
    }
    int money() const
    {
        return coins;
    }
    bool isAlive() const
    {
        return health > 0;
    }
    Inventory &bag()
    {
        return inventory;
    }
    const Inventory &bag() const
    {
        return inventory;
    }
    std::string showInventory() const
    {
        return inventory.showItems();
    }
};
