// Standard includes
#include <fstream>
#include <iomanip>
#include <cstdlib>
#include <filesystem>
#include <utility>
#include <sourceguy/terminal.hpp>
#include <sourceguy/print.hpp>

// Custom includes
#include "save.hpp"
#include "player.hpp"
#include "ptr.hpp"

bool get_save_name(std::string& filename) {
#ifndef _WIN32
    auto base = std::getenv("HOME");
    constexpr auto variable = "HOME";
#else
    auto base = std::getenv("APPDATA");
    constexpr auto variable = "APPDATA";
#endif

    if (!ptr::valid(base) || ptr::empty(base)) {
        print::errorln("Cannot locate save file: ", variable, " is not set.");
        return false;
    }
    #ifndef _WIN32
        filename = (std::filesystem::path(base) / "share" / ".lifecpp-world" / "save.dat").string();
    #else
        filename = (std::filesystem::path(base) / ".lifecpp-world" / "save.dat").string();
    #endif
    return true;
}

bool get_save_exists() {
    std::string filename;
    if (!get_save_name(filename)) {
        return false;
    }
    return std::filesystem::exists(filename);
}


bool Save::saveGame(Player &player, const std::string &path) {
    const auto parent = std::filesystem::path(path).parent_path();
    std::error_code error;
    if (!parent.empty()) {
        std::filesystem::create_directories(parent, error);
    }
    if (error) {
        terminal::set_color(TERMINAL_COLOR_RED);
        print::errorln("Failed to create save directory: ", error.message());
        terminal::set_color(TERMINAL_COLOR_DEFAULT);
        return false;
    }

    std::ofstream file(path);
    if (!file) {
        terminal::set_color(TERMINAL_COLOR_RED);
        print::errorln("Failed to open file for saving: ", path);
        terminal::set_color(TERMINAL_COLOR_DEFAULT);
        return false;
    }
    file << "LIFE_CPP_SAVE " << VERSION << '\n'
         << std::quoted(player.name) << '\n'
         << player.age << ' ' << player.health << ' ' << player.happiness << ' ' << player.money << ' '
         << player.social << ' ' << std::quoted(player.job) << ' ' << player.married << ' ' << player.children << ' '
         << player.ownsHouse << ' ' << player.retired << '\n';

    file.close();
    if (!file) {
        terminal::set_color(TERMINAL_COLOR_RED);
        print::errorln("Failed to write save file: ", path);
        terminal::set_color(TERMINAL_COLOR_DEFAULT);
        return false;
    }
    return true;
}

bool Save::loadGame(Player &player, const std::string &path) {
    std::ifstream file(path);
    if (!file) {
        terminal::set_color(TERMINAL_COLOR_RED);
        print::errorln("Failed to open save file: ", path);
        terminal::set_color(TERMINAL_COLOR_DEFAULT);
        return false;
    }

    std::string header;
    file >> header;
    if (header != "LIFE_CPP_SAVE") {
        terminal::set_color(TERMINAL_COLOR_RED);
        print::errorln("Invalid save file: ", path);
        terminal::set_color(TERMINAL_COLOR_DEFAULT);
        return false;
    }

    int version = 0;
    if (!(file >> version)) {
        terminal::set_color(TERMINAL_COLOR_RED);
        print::errorln("Invalid save file version: ", path);
        terminal::set_color(TERMINAL_COLOR_DEFAULT);
        return false;
    }
    if (version != VERSION) {
        terminal::set_color(TERMINAL_COLOR_RED);
        print::errorln("Unsupported save file version: ", version);
        terminal::set_color(TERMINAL_COLOR_DEFAULT);
        return false;
    }

    Player loadedPlayer(player.name);
    file >> std::quoted(loadedPlayer.name)
         >> loadedPlayer.age >> loadedPlayer.health >> loadedPlayer.happiness >> loadedPlayer.money
         >> loadedPlayer.social >> std::quoted(loadedPlayer.job) >> loadedPlayer.married >> loadedPlayer.children
         >> loadedPlayer.ownsHouse >> loadedPlayer.retired;

    if (!file) {
        terminal::set_color(TERMINAL_COLOR_RED);
        print::errorln("Failed to read save file: ", path);
        terminal::set_color(TERMINAL_COLOR_DEFAULT);
        return false;
    }
    player = std::move(loadedPlayer);
    return true;
}
