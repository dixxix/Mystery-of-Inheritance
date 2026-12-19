#include "Game.h"
#include "MagicItem.h"
#include "Session.h"
#include <chrono>
#include <fstream>

#include <iostream>
#include <stdexcept>

void check(bool condition)
{
    if (!condition)
        throw std::runtime_error("Проверка игры не пройдена");
}

template <int N> void play(Game &game, const char *const (&actions)[N])
{
    for (int i = 0; i < N; ++i)
        game.processChoice(actions[i]);
}

template <int N> void play(Session &session, const char *const (&actions)[N])
{
    for (int i = 0; i < N; ++i)
        check(session.handle(actions[i]).find("\"failed\":true") == std::string::npos);
}

void rejectMove(Game &game, int place)
{
    try
    {
        game.moveToLocation(place);
    }
    catch (const std::exception &)
    {
        return;
    }
    throw std::runtime_error("Игра разрешила недоступный переход");
}

void rejectChoice(Game &game, const std::string &action)
{
    try
    {
        game.processChoice(action);
    }
    catch (const std::exception &)
    {
        return;
    }
    throw std::runtime_error("Игра разрешила недоступное действие");
}
int main()
{
    Game g;
    check(g.hero().lives() == 3 && g.hero().money() == 250);
    rejectMove(g, -1);
    rejectMove(g, Secret);
    rejectMove(g, Workshop);
    rejectChoice(g, "heal");
    check(g.hero().bag().hasItem(Heal));
    rejectChoice(g, "destroy");
    rejectMove(g, Store);
    rejectMove(g, Forest);
    rejectChoice(g, "sell");
    check(g.visited() == 0);
    g.moveToLocation(Shop);
    check(g.visited() == 0);
    check(!g.found(0));
    check(g.summary().find("Лев") == std::string::npos);
    check(g.objective().find("письмо") != std::string::npos);
    Game intro;
    play(intro, {"unseal", "bottles", "violet"});
    check(intro.summary().find("кристалл") != std::string::npos);
    check(intro.summary().find("брат") == std::string::npos);
    rejectChoice(intro, "welcome");
    play(intro, {"blue", "clock", "back", "welcome"});
    check(intro.summary().find("переправ") == std::string::npos);
    play(intro, {"paw"});
    check(intro.summary().find("переправ") != std::string::npos);
    play(intro, {"offer"});
    rejectMove(intro, Forest);
    check(intro.showMenu().speaker == "У порога");
    play(intro, {"wizard", "forest", "listen", "trace", "freeWolf", "stone", "search", "dryLeaf",
                 "dewleaf", "gather", "shop", "merchant", "favor", "back", "give"});
    check(intro.hero().bag().hasItem(Amulet) && intro.hero().money() == 285);
    rejectChoice(intro, "keep");
    play(intro, {"admit"});
    check(intro.showMenu().speaker == "Незнакомец");
    check(intro.summary().find("брат") == std::string::npos);
    check(intro.history().find("брат Агаты") == std::string::npos);
    play(intro, {"keep"});
    check(intro.showMenu().speaker == "Брат Агаты" && intro.showMenu().portrait == "stranger");
    check(intro.showMenu().text.find("я её брат") != std::string::npos);
    check(intro.history().find("брат Агаты") != std::string::npos);
    check(intro.history().find("Лев") == std::string::npos);
    check(intro.objective().find("книгу") != std::string::npos);
    check(intro.summary().find("Брат Агаты") != std::string::npos);
    play(intro, {"back"});
    check(intro.showMenu().portrait != "stranger");
    play(intro, {"store", "clasp", "book"});
    check(!intro.hero().bag().hasItem(Book));
    play(intro, {"ring0", "ring0", "ring1", "ring2", "back", "shop", "store", "clasp"});
    check(intro.showMenu().puzzle == "212");
    play(intro, {"ring2", "book"});
    check(intro.hero().bag().hasItem(Book));
    check(intro.objective().find("ключ") != std::string::npos);
    play(intro, {"workshop", "guard"});
    check(intro.showMenu().text.find("сундука") != std::string::npos);
    check(intro.summary().find("Лев") == std::string::npos);
    play(g, {"unseal", "clock", "back", "bottles", "blue", "welcome", "passenger"});
    check(g.found(0));
    play(g,
         {"sell",     "wizard", "merchant", "buyAmulet", "back",  "forest", "fight", "heal",  "search",
          "dewleaf",  "gather", "gather",   "shop",      "give",  "admit",  "ask",   "keep",  "store",
          "clasp",    "ring0",  "ring0",    "ring1",     "ring2", "ring2",  "book",  "chest", "moon",
          "workshop", "brew",   "dew",      "silver",    "guard", "open"});
    check(g.hero().money() == 280 && g.hero().lives() == 3);
    check(g.visited() == (1u << PlaceCount) - 1);
    check(g.place() == Secret && !g.canInherit());
    rejectChoice(g, "inherit");
    rejectChoice(g, "destroy");
    play(g, {"keySlot", "washSlot", "lightSlot", "keySlot", "destroy"});
    check(g.result() == Legacy);
    rejectChoice(g, "touch");
    rejectMove(g, Shop);

    Game heir;
    play(heir, {"unseal", "clock", "back", "bottles", "blue", "welcome", "passenger", "refuse", "wizard",
                "merchant", "trade", "buyAmulet", "back", "give", "admit", "keep"});
    heir.moveToLocation(Forest);
    play(heir, {"hide",     "stone", "search", "dewleaf", "gather", "shop",  "store", "chest",
                "moon",     "clasp", "ring0",  "ring0",   "ring1",  "ring2", "ring2", "book",
                "workshop", "diary", "brew",   "dew",     "silver", "guard", "open"});
    check(heir.canInherit());
    play(heir, {"washSlot", "lightSlot", "keySlot", "inherit"});
    check(heir.result() == Heir);

    Game evil;
    play(evil, {"unseal", "clock", "back", "bottles", "blue", "welcome", "passenger", "offer", "wizard",
                "skip", "noon", "midnight", "admit", "sellCrystal"});
    check(evil.result() == Curse && evil.hero().money() == 365 && !evil.hero().bag().hasItem(Crystal));
    Game neutral;
    play(neutral, {"unseal", "clock", "back", "bottles", "blue", "welcome", "passenger", "refuse",
                   "wizard", "sale", "back", "sale", "sellShop"});
    check(neutral.result() == NewLife);
    Game trap;
    play(trap, {"unseal", "clock", "back", "bottles", "blue", "welcome", "passenger", "refuse", "wizard",
                "skip", "midnight", "admit", "keep", "store"});
    play(trap, {"chest", "sun", "fire", "sun"});
    check(trap.result() == Defeat && trap.hero().lives() == 0);
    rejectChoice(trap, "heal");

    Game alternate;
    play(alternate, {"unseal", "clock",  "back",     "bottles", "blue",      "welcome", "passenger",
                     "sell",   "wizard", "merchant", "buyHerb", "buyAmulet", "back",    "give",
                     "admit",  "keep",   "store",    "clasp",   "ring0",     "ring0",   "ring1",
                     "ring2",  "ring2",  "book",     "chest",   "ward",      "workshop"});
    check(!alternate.hero().bag().hasItem(Amulet));
    rejectChoice(alternate, "brew");
    alternate.moveToLocation(Forest);
    play(alternate, {"fight", "search", "dewleaf", "gather", "workshop", "brew", "dew", "silver",
                     "guard", "open", "washSlot", "lightSlot", "keySlot", "touch", "touch"});
    check(alternate.result() == Defeat);
    Game cat;
    play(cat, {"unseal", "clock",    "back",   "bottles", "blue",    "welcome", "passenger", "offer",
               "wizard", "forest",   "cat",    "stone",   "search",  "dewleaf", "gather",    "shop",
               "skip",   "midnight", "admit",  "keep",    "store",   "clasp",   "ring0",     "ring0",
               "ring1",  "ring2",    "ring2",  "book",    "chest",   "moon",    "workshop",  "brew",
               "dew",    "golden",   "silver", "guard",   "lineage", "guard",   "open"});
    check(cat.hero().lives() == 2);
    check(cat.objective().find("дневнике") != std::string::npos);
    rejectChoice(cat, "name");
    play(cat, {"back", "diary", "guard", "open", "name", "washSlot", "lightSlot", "keySlot", "hint"});
    check(cat.place() == Secret && !cat.canInherit());
    check(cat.showMenu().text.find("Лев погибнет") != std::string::npos);
    cat.moveToLocation(Shop);
    play(cat, {"merchant", "buyAmulet"});
    cat.moveToLocation(Secret);
    play(cat, {"inherit"});
    check(cat.result() == Heir);
    check(cat.summary() == cat.showMenu().text);
    Game price;
    play(price, {"unseal", "clock", "back",     "bottles", "blue",   "welcome",  "passenger", "refuse",
                 "wizard", "skip",  "midnight", "admit",   "keep",   "store",    "chest",     "moon",
                 "clasp",  "ring0", "ring0",    "ring1",   "ring2",  "ring2",    "book",      "workshop",
                 "forest", "hide",  "search",   "dewleaf", "gather", "workshop", "brew",      "dew",
                 "silver", "guard", "open",     "price"});
    check(price.hero().lives() == 2 && price.place() == Secret);
    namespace fs = std::filesystem;
    fs::path directory =
        fs::temp_directory_path() /
        ("arcane-quest-" + std::to_string(std::chrono::steady_clock::now().time_since_epoch().count()));
    Session route(directory);
    play(route, {"unseal", "clock", "back", "bottles", "blue", "welcome", "passenger", "offer", "wizard",
                 "forest", "shop", "save", "new"});
    check(route.handle("ready").find("\"visited\":0,") != std::string::npos);
    check(route.handle("load").find("\"visited\":5,") != std::string::npos);
    Session session(directory);
    check(session.handle("ready").find("\"visited\":5,") != std::string::npos);
    session.handle("new");
    play(session, {"unseal", "clock", "back", "bottles", "blue", "welcome", "passenger", "sell",
                   "wizard", "skip", "midnight", "admit", "save", "sellCrystal"});
    check(session.handle("prefs:20 50 0 1 1") == "{\"prefsSaved\":true}");
    check(session.handle("prefs:150 50 0 1 1") == "{\"prefsSaved\":false}");
    check(session.handle("prefs:20 50 0 1 1 2") == "{\"prefsSaved\":false}");
    check(session.handle("prefs:20 50 0 1 1 0") == "{\"prefsSaved\":true}");
    check(session.handle("ready").find("\"preferences\":\"20 50 0 1 1 0 85\"") != std::string::npos);
    check(session.handle("prefs:20 50 0 1 1 0 101") == "{\"prefsSaved\":false}");
    check(session.handle("prefs:20 50 0 1 1 0 63") == "{\"prefsSaved\":true}");
    Session restored(directory);
    const std::string home = restored.handle("ready");
    check(home.find("\"progress\":false") != std::string::npos);
    check(home.find("\"unlocked\":2") != std::string::npos);
    check(home.find("\"preferences\":\"20 50 0 1 1 0 63\"") != std::string::npos);
    check(restored.handle("ready").find("Проклятый магазин") != std::string::npos);
    check(restored.handle("load").find("Незнакомец") != std::string::npos);
    check(restored.handle("new").find("Письмо нотариуса") != std::string::npos);
    check(restored.handle("load").find("Незнакомец") != std::string::npos);
    check(restored.handle("ready").find("\"progress\":true") != std::string::npos);
    restored.handle("ask");
    check(restored.handle("keep").find("\"speaker\":\"Лев, брат Агаты\"") != std::string::npos);
    check(restored.handle("ready").find("\"summary\":\"Брат Агаты") != std::string::npos);
    restored.handle("save");
    restored.handle("store");
    check(restored.handle("load").find("я её брат") != std::string::npos);
    check(restored.handle("store").find("\"place\":1") != std::string::npos);
    check(restored.handle("new").find("\"unlocked\":2") != std::string::npos);
    Session puzzle(directory);
    play(puzzle,
         {"new", "unseal", "clock", "back", "bottles", "blue", "welcome", "paw", "refuse", "wizard",
          "skip", "midnight", "admit", "keep", "store", "clasp", "ring1", "save", "new"});
    check(puzzle.handle("load").find("\"puzzle\":\"011\"") != std::string::npos);
    check(Session(directory).handle("ready").find("\"puzzle\":\"011\"") != std::string::npos);
    fs::remove(directory / "story-v3.txt");
    fs::remove(directory / "bookmark-v3.txt");
    // Полный маршрут версии 2.3, включая сохранение перед выбором финала.
    std::string old = "unseal\nwelcome\noffer\nforest\ncat\nstone\ngather\ngather\nshop\ngive\nkeep\nsto"
                      "re\nbook\nchest\nmoon\nworkshop\ndiary\nbrew\nsilver\nguard\nopen\n";
    std::ofstream(directory / "story-v2.txt") << old;
    std::ofstream(directory / "bookmark-v2.txt") << "unseal\nwelcome\nsell\nskip\nmidnight\n";
    Session migrated(directory);
    check(migrated.handle("ready").find("Уничтожить Сердце") != std::string::npos);
    check(migrated.handle("destroy").find("\"ending\":1") != std::string::npos);
    check(Session(directory).handle("ready").find("\"ending\":1") != std::string::npos);
    check(migrated.handle("load").find("Незнакомец") != std::string::npos);
    std::ifstream original(directory / "story-v2.txt");
    std::string saved, line;
    while (std::getline(original, line))
        saved += line + "\n";
    check(saved == old && !original.bad());
    original.close();
    fs::remove(directory / "story-v3.txt");
    fs::remove(directory / "profile-v1.txt");
    fs::remove(directory / "story-v2.txt");
    fs::remove(directory / "bookmark-v2.txt");
    fs::remove(directory);
    Player p("Тест");
    p.takeDamage(2);
    p.heal(10);
    check(p.lives() == 3);
    {
        bool rejected = false;
        try
        {
            p.pay(300);
        }
        catch (const std::exception &)
        {
            rejected = true;
        }
        check(rejected);
    }
    {
        bool rejected = false;
        try
        {
            p.bag().addItem(Key, nullptr);
        }
        catch (const std::exception &)
        {
            rejected = true;
        }
        check(rejected);
    }
    {
        bool rejected = false;
        try
        {
            p.bag().removeItem(Amulet);
        }
        catch (const std::exception &)
        {
            rejected = true;
        }
        check(rejected);
    }
    {
        bool rejected = false;
        try
        {
            p.takeDamage(-1);
        }
        catch (const std::exception &)
        {
            rejected = true;
        }
        check(rejected);
    }
    std::cout << "Все четыре концовки, поражение, инвентарь и проверки действий пройдены.\n";
}
