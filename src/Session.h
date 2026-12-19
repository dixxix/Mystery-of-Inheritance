#pragma once
#include "Game.h"
#include <filesystem>

// Обработка команд окна и сохранение партии.
class Session
{
    Game game;
    std::filesystem::path folder;
    std::string history, warning;
    int unlocked = 0;
    std::string preferences = "32 60 0 0 0 1 85";
    bool readPreferences(const std::string &value);
    void recordEnding();
    void writeFile(const char *slot, const std::string &value) const;
    static void play(Game &target, const std::string &command);
    static void replay(Game &target, std::string &historyText, const std::string &action);
    void restore(const char *slot);
    void save(const char *slot) const;
    std::string snapshot(const std::string &feedback) const;

  public:
    explicit Session(const std::filesystem::path &directory);
    std::string handle(const std::string &command);
};
