#pragma once
#include <string>

class Character
{
  protected:
    std::string name, description;

  public:
    Character(std::string name, std::string description);
    virtual ~Character() = default;
    virtual std::string interact() const = 0;
    virtual std::string showInfo() const;
    const std::string &title() const
    {
        return name;
    }
};
