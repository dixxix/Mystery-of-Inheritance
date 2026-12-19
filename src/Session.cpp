#include "Session.h"
#include "MagicItem.h"
#include <fstream>
#include <sstream>
#include <stdexcept>
#include <utility>

namespace
{
const char profile[] = "profile-v1.txt";
const char autosave[] = "story-v3.txt";
const char oldStory[] = "story-v2.txt";
const char bookmark[] = "bookmark-v3.txt";
const char oldBookmark[] = "bookmark-v2.txt";
std::string quote(const std::string &value)
{
    std::string result = "\"";
    for (size_t i = 0; i < value.size(); ++i)
    {
        unsigned char c = static_cast<unsigned char>(value[i]);
        if (c == '"' || c == '\\')
            result += '\\';
        if (c == '\n')
            result += "\\n";
        else if (c >= 32)
            result += static_cast<char>(c);
    }
    return result + '"';
}
} // namespace

Session::Session(const std::filesystem::path &directory) : folder(directory)
{
    try
    {
        std::filesystem::create_directories(folder);
        std::ifstream in(folder / profile);
        int mask;
        std::string values;
        if (in >> mask && mask >= 0 && mask <= 15 && std::getline(in, values))
        {
            unlocked = mask;
            readPreferences(values);
        }
        in.close();
        if (std::filesystem::exists(folder / autosave) || std::filesystem::exists(folder / oldStory))
            restore(autosave);
    }
    catch (const std::exception &)
    {
        warning = "Не удалось открыть автосохранение. Начата новая игра.";
    }
}

bool Session::readPreferences(const std::string &value)
{
    int music, effects, mute, reduced, large, manual = 1, voice = 85;
    std::istringstream input(value);
    char extra;
    if (!(input >> music >> effects >> mute >> reduced >> large))
        return false;
    input >> std::ws;
    if (!input.eof())
    {
        if (!(input >> manual))
            return false;
        input >> std::ws;
        if (!input.eof() && (!(input >> voice) || input >> extra))
            return false;
    }
    if (voice < 0 || voice > 100 || manual < 0 || manual > 1 || music < 0 || music > 100 ||
        effects < 0 || effects > 100 || mute < 0 || mute > 1 || reduced < 0 || reduced > 1 ||
        large < 0 || large > 1)
        return false;
    std::ostringstream data;
    data << music << ' ' << effects << ' ' << mute << ' ' << reduced << ' ' << large << ' ' << manual
         << ' ' << voice;
    preferences = data.str();
    return true;
}

void Session::recordEnding()
{
    if (game.result() < Legacy || game.result() > Heir)
        return;
    int bit = 1 << (game.result() - 1);
    if (unlocked & bit)
        return;
    unlocked |= bit;
    writeFile(profile, std::to_string(unlocked) + " " + preferences);
}

void Session::play(Game &target, const std::string &command)
{
    if (command.size() == 6 && command.compare(0, 5, "move:") == 0)
        target.moveToLocation(command.back() - '0');
    else
        target.processChoice(command);
}

// Восстанавливаем решения на временной игре. Ошибка чтения не меняет текущую партию.
void Session::replay(Game &target, std::string &historyText, const std::string &action)
{
    play(target, action);
    historyText += action + "\n";
}

void Session::restore(const char *slot)
{
    const bool legacy = !std::filesystem::exists(folder / slot);
    const char *oldSlot = std::string(slot) == autosave ? oldStory : oldBookmark;
    std::ifstream in(folder / (legacy ? oldSlot : slot));
    if (!in)
        throw std::runtime_error("Не удалось открыть сохранение.");
    Game next;
    std::string move, loaded;
    // Старые партии хранят только ходы. Достраиваем пропущенные этапы
    // в памяти и записываем их вместе с остальными ходами в новый слот.
    bool gathered = false, altarReady = false;
    while (std::getline(in, move))
    {
        if (!legacy)
        {
            replay(next, loaded, move);
            continue;
        }
        if (move == "welcome")
        {
            const char *steps[] = {"clock", "back", "bottles", "blue"};
            for (int i = 0; i < 4; ++i)
                replay(next, loaded, steps[i]);
        }
        else if (move == "gather" && !gathered)
        {
            replay(next, loaded, "search");
            replay(next, loaded, "dewleaf");
            gathered = true;
        }
        else if (move == "book")
        {
            const char *steps[] = {"clasp", "ring0", "ring0", "ring1", "ring2", "ring2"};
            for (int i = 0; i < 6; ++i)
                replay(next, loaded, steps[i]);
        }
        replay(next, loaded, move);
        if (move == "welcome")
            replay(next, loaded, "passenger");
        if (move == "sell" || move == "offer" || move == "refuse")
            replay(next, loaded, "wizard");
        if (move == "give" || move == "midnight")
            replay(next, loaded, "admit");
        if (move == "brew")
            replay(next, loaded, "dew");
        if (next.place() == Secret && !altarReady)
        {
            replay(next, loaded, "washSlot");
            replay(next, loaded, "lightSlot");
            replay(next, loaded, "keySlot");
            altarReady = true;
        }
    }
    if (!in.eof())
        throw std::runtime_error("Ошибка чтения сохранения.");
    game = next;
    game.notice.clear();
    history = loaded;
}

void Session::save(const char *slot) const
{
    writeFile(slot, history);
}

void Session::writeFile(const char *slot, const std::string &value) const
{
    std::filesystem::path temp = folder / (std::string(slot) + ".tmp");
    std::ofstream out(temp, std::ios::trunc);
    out << value;
    out.close();
    std::error_code error;
    if (out)
        std::filesystem::rename(temp, folder / slot, error);
    if (!out || error)
        throw std::runtime_error("Не удалось сохранить игру. Проверьте доступ к папке сохранений.");
}

std::string Session::handle(const std::string &command)
{
    std::string feedback = std::exchange(warning, "");
    try
    {
        if (command.compare(0, 6, "prefs:") == 0)
        {
            if (!readPreferences(command.substr(6)))
                return "{\"prefsSaved\":false}";
            try
            {
                writeFile(profile, std::to_string(unlocked) + " " + preferences);
                return "{\"prefsSaved\":true}";
            }
            catch (const std::exception &)
            {
                return "{\"prefsSaved\":false}";
            }
        }
        if (command == "save")
        {
            save(bookmark);
            feedback = "Игра сохранена.";
        }
        else if (command != "ready")
        {
            if (command == "load")
            {
                restore(bookmark);
                feedback = "Сохранение загружено.";
            }
            else if (command == "new")
            {
                game = Game();
                history.clear();
            }
            else
            {
                play(game, command);
                history += command + "\n";
            }
            save(autosave);
        }
        recordEnding();
    }
    catch (const std::exception &e)
    {
        std::string result = snapshot(e.what());
        result.insert(1, "\"failed\":true,");
        return result;
    }
    return snapshot(feedback.empty() ? game.notice : feedback);
}

std::string Session::snapshot(const std::string &feedback) const
{
    Scene scene = game.showMenu();
    std::error_code error;
    std::ostringstream json;
    json << std::boolalpha << "{\"place\":" << game.place() << ",\"visited\":" << game.visited()
         << ",\"progress\":" << (!history.empty() && game.result() == Playing)
         << ",\"unlocked\":" << unlocked << ",\"preferences\":" << quote(preferences)
         << ",\"speaker\":" << quote(scene.speaker) << ",\"line\":" << quote(scene.text)
         << ",\"rune\":" << game.protectedCrystal() << ",\"puzzle\":" << quote(scene.puzzle)
         << ",\"portrait\":" << quote(scene.portrait) << ",\"hp\":" << game.hero().lives()
         << ",\"coins\":" << game.hero().money() << ",\"chapter\":" << game.stage()
         << ",\"ending\":" << game.result() << ",\"task\":" << quote(game.objective())
         << ",\"summary\":" << quote(game.summary()) << ",\"history\":" << quote(game.history())
         << ",\"message\":" << quote(feedback) << ",\"saved\":"
         << (std::filesystem::exists(folder / bookmark, error) ||
             std::filesystem::exists(folder / oldBookmark, error))
         << ",\"actions\":[";
    for (int i = 0; i < scene.count; ++i)
    {
        const Choice &choice = scene.choices[i];
        json << (i ? ",[" : "[") << quote(choice.id) << ',' << quote(choice.label) << ']';
    }
    json << "],\"places\":[";
    for (int i = 0; i < PlaceCount; ++i)
    {
        const Location &room = game.location(i);
        json << (i ? ",[" : "[") << quote(room.title()) << ',' << room.isLocked() << ']';
    }
    json << "],\"items\":[";
    bool first = true;
    for (int i = 0; i < KindCount; ++i)
    {
        Kind k = static_cast<Kind>(i);
        if (int n = game.hero().bag().count(k))
        {
            json << (first ? "[" : ",[") << i << ',' << quote(item(k).title()) << ','
                 << quote(item(k).showInfo()) << ',' << n << ']';
            first = false;
        }
    }
    json << "],\"notes\":[" << game.found(0) << ',' << game.found(1) << ',' << game.found(2) << "]}";
    return json.str();
}
