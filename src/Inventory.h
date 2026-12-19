#pragma once
#include "Item.h"

class Inventory
{
    // Предметы принадлежат общему каталогу. Инвентарь хранит ссылки и количество.
    struct Slot
    {
        const Item *object = nullptr;
        int count = 0;
    };
    Slot slots[KindCount];

  public:
    void addItem(Kind kind);
    void addItem(Kind kind, const Item *object);
    void removeItem(Kind kind);
    int count(Kind kind) const;
    bool hasItem(Kind kind) const
    {
        return count(kind) != 0;
    }
    std::string showItems() const;
};
