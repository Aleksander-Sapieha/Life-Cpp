#include <iostream>
#include <fstream>
#include <iomanip>
#include <cstdlib>
#include <filesystem>
#include <utility>

#include "save.hpp"
#include "player.hpp"

bool get_save_name(std::string &filename) {
    #ifndef _WIN32
        const char *base = std::getenv("HOME");
        const char *variable = "HOME";
    #else
        const char *base = std::getenv("APPDATA");
        const char *variable = "APPDATA";
    #endif
        if (base == nullptr || *base == '\0') {
            std::cerr << "Cannot locate save file: " << variable << " is not set." << std::endl;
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
        std::cerr << "Failed to create save directory: " << error.message() << std::endl;
        return false;
    }

    std::ofstream file(path);
    if (!file) {
        std::cerr << "Failed to open file for saving: " << path << std::endl;
        return false;
    }
    file << "LIFE_CPP_SAVE " << VERSION << '\n'
         << std::quoted(player.name) << '\n'
         << player.age << ' ' << player.health << ' ' << player.happiness << ' ' << player.money << ' '
         << player.social << ' ' << std::quoted(player.job) << ' ' << player.married << ' ' << player.children << ' '
         << player.ownsHouse << ' ' << player.retired << '\n';

    file.close();
    if (!file) {
        std::cerr << "Failed to write save file: " << path << std::endl;
        return false;
    }
    return true;
}

bool Save::loadGame(Player &player, const std::string &path) {
    std::ifstream file(path);
    if (!file) {
        std::cerr << "Failed to open save file: " << path << std::endl;
        return false;
    }

    std::string header;
    file >> header;
    if (header != "LIFE_CPP_SAVE") {
        std::cerr << "Invalid save file: " << path << std::endl;
        return false;
    }

    int version = 0;
    if (!(file >> version)) {
        std::cerr << "Invalid save file version: " << path << std::endl;
        return false;
    }
    if (version != VERSION) {
        std::cerr << "Unsupported save file version: " << version << std::endl;
        return false;
    }

    Player loadedPlayer(player.name);
    file >> std::quoted(loadedPlayer.name)
         >> loadedPlayer.age >> loadedPlayer.health >> loadedPlayer.happiness >> loadedPlayer.money
         >> loadedPlayer.social >> std::quoted(loadedPlayer.job) >> loadedPlayer.married >> loadedPlayer.children
         >> loadedPlayer.ownsHouse >> loadedPlayer.retired;

    if (!file) {
        std::cerr << "Failed to read save file: " << path << std::endl;
        return false;
    }
    player = std::move(loadedPlayer);
    return true;
}