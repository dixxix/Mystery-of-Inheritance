#include "MagicItem.h"
#include "Player.h"
#include <stdexcept>

MagicItem::MagicItem(std::string n, std::string d, int v, std::string e, int p)
    : Item(n, d, v), magicPower(p), effect(e)
{
}

void MagicItem::use(Player &player) const
{
    if (!magicPower)
        throw std::runtime_error(effect);
    if (player.lives() >= 3)
        throw std::runtime_error("Все три жизни уже на месте.");
    player.heal(magicPower);
}

std::string MagicItem::showInfo() const
{
    return description + " " + effect;
}

const Item &item(Kind kind)
{
    static const MagicItem catalog[] = {
        {"Зелье восстановления", "Пахнет мёдом и хвоей.", 15, "Возвращает одну жизнь.", 1},
        {"Зелье невидимости", "Скрывает от чужих глаз.", 30, "Поможет пройти мимо оборотня."},
        {"Письмо и записка", "Нотариус прислал завещание.", 0, "К нему приложена записка Агаты."},
        {"Магический кристалл", "Открывает склад Агаты.", 100, "У алтаря даёт свет."},
        {"Золотой ключ", "На бородке выгравирован месяц.", 0, "Отпирает тайную комнату."},
        {"Лунная трава", "Цветёт у ручья.", 15, "По пучку на руну и на зелье."},
        {"Старинная книга", "На полях остался рецепт.", 0, "Открывает путь в мастерскую."},
        {"Амулет защиты", "Нужен у алтаря.", 40, "Если применить раньше, рассыплется."},
        {"Зелье печати", "Проявляет замок.", 0, "Смывает пепел с алтаря."}};
    static_assert(sizeof(catalog) / sizeof(*catalog) == KindCount);
    if (kind < 0 || kind >= KindCount)
        throw std::out_of_range("Неизвестный предмет");
    return catalog[kind];
}
