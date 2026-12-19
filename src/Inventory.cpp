#include "Inventory.h"
#include "MagicItem.h"
#include <stdexcept>

void Inventory::addItem(Kind kind)
{
    addItem(kind, &item(kind));
}

void Inventory::addItem(Kind kind, const Item *object)
{
    if (!object || object != &item(kind))
        throw std::invalid_argument("Нет такого предмета");
    slots[kind].object = object;
    ++slots[kind].count;
}

void Inventory::removeItem(Kind kind)
{
    if (!hasItem(kind))
        throw std::out_of_range("В сумке нет этого предмета");
    if (--slots[kind].count == 0)
        slots[kind].object = nullptr;
}

int Inventory::count(Kind kind) const
{
    if (kind < 0 || kind >= KindCount)
        throw std::out_of_range("Неверный номер ячейки");
    return slots[kind].count;
}

std::string Inventory::showItems() const
{
    std::string result;
    for (int i = 0; i < KindCount; i++)
    {
        const Slot &s = slots[i];
        if (s.object)
            result += s.object->title() + " × " + std::to_string(s.count) + "\n";
    }
    return result;
}
