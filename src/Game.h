#pragma once
#include "Player.h"
#include "Location.h"

struct Choice
{
    std::string id, label;
};
struct Scene
{
    std::string speaker, text, portrait;
    Choice choices[6];
    int count = 0;
    std::string puzzle; // Состояние интерактивного предмета в центре сцены.
    void add(std::string id, std::string label);
};

enum Ending
{
    Playing,
    Legacy,
    Curse,
    NewLife,
    Heir,
    Defeat
};
enum Chapter
{
    Arrival,
    LetterRead,
    Customer,
    Ingredient,
    Deal,
    Mystery,
    Final
};

class Game
{
    Player player;
    Location places[PlaceCount];
    Place current = Shop;
    // Восстанавливается из ходов. Вход в лавку из пролога не считается возвращением.
    unsigned arrivals = 0;
    Chapter chapter = Arrival;
    Ending ending = Playing;
    enum Mode
    {
        Normal,
        Merchant,
        Chest,
        Guardian,
        Sale,
        Oath,
        Cauldron,
        Past,
        Echo,
        Clock,
        Bottles,
        Flowers,
        Clasp,
        Infusion,
        Tracks,
        Farewell
    } mode = Normal;
    bool asked = false, wolfGone = false, friendly = false, traded = false;
    bool notes[3]{};
    bool savedCat = false, rune = false;
    bool clockSeen = false, stocked = false, confided = false, metWizard = false, admitted = false;
    bool checkedPaw = false, heardStory = false;
    bool heardChain = false, freedWolf = false, identified = false, favor = false;
    int rings[3]{0, 0, 1};
    int ritual = 0;
    bool explorationScene(Scene &s) const;
    bool explore(const std::string &id);
    std::string nextStep() const;
    bool has(Kind k) const
    {
        return player.bag().hasItem(k);
    }
    bool ready() const;
    void shopScene(Scene &scene) const;
    void apply(const std::string &id);
    void checkEnding();

  public:
    Game();
    const Player &hero() const
    {
        return player;
    }
    unsigned visited() const
    {
        return arrivals;
    }
    Place place() const
    {
        return current;
    }
    const Location &location(int index) const;
    Chapter stage() const
    {
        return chapter;
    }
    Ending result() const
    {
        return ending;
    }
    bool found(int index) const;
    bool canInherit() const;
    bool protectedCrystal() const
    {
        return rune;
    }
    std::string history() const;
    std::string summary() const;
    std::string objective() const;
    std::string notice;
    Scene showMenu() const;
    void moveToLocation(int index);
    void processChoice(const std::string &id);
};
