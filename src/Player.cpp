#include "Player.h"
#include <stdexcept>

Player::Player(std::string n) : Character(n, "владелец магазина")
{
    inventory.addItem(Heal);
    inventory.addItem(Invisible);
}

std::string Player::interact() const
{
    return showInfo() + "\n" + showInventory();
}

void Player::takeDamage(int damage)
{
    if (damage <= 0)
        throw std::invalid_argument("Неверное значение урона");
    health = damage >= health ? 0 : health - damage;
}

void Player::heal(int amount)
{
    if (amount <= 0 || !isAlive())
        throw std::invalid_argument("Нельзя восстановить жизнь");
    health = amount >= 3 - health ? 3 : health + amount;
}

void Player::earn(int amount)
{
    if (amount < 0)
        throw std::invalid_argument("Неверная сумма");
    coins += amount;
}

void Player::pay(int amount)
{
    if (amount < 0 || amount > coins)
        throw std::invalid_argument("Недостаточно монет");
    coins -= amount;
}
