#pragma once
#include <string>

class Player;
enum Kind
{
    Heal,
    Invisible,
    Letter,
    Crystal,
    Key,
    Herb,
    Book,
    Amulet,
    Elixir,
    KindCount
};

class Item
{
  protected:
    std::string name, description;
    int value;

  public:
    Item(std::string name, std::string description, int value);
    virtual ~Item() = default;
    virtual void use(Player &player) const = 0;
    virtual std::string showInfo() const;
    const std::string &title() const
    {
        return name;
    }
    int price() const
    {
        return value;
    }
};
