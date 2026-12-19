#include "Item.h"
#include <stdexcept>

Item::Item(std::string n, std::string d, int v) : name(n), description(d), value(v)
{
    if (n.empty() || v < 0)
        throw std::invalid_argument("Неверные данные предмета");
}

std::string Item::showInfo() const
{
    return description;
}
