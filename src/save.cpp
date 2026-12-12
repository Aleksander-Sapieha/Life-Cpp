// Standard includes
#include <fstream>
#include <iomanip>
#include <cstdlib>
#include <filesystem>
#include <utility>

// Custom includes
#include "save.hpp"
#include "player.hpp"
#include "print.hpp"

bool get_save_name(std::string &filename) {
    #ifndef _WIN32
        const char *base = std::getenv("HOME");
        const char *variable = "HOME";
    #else
        const char *base = std::getenv("APPDATA");
        const char *variable = "APPDATA";
    #endif
        if (base == nullptr || *base == '\0') {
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
        print::errorln("Failed to create save directory: ", error.message());
        return false;
    }

    std::ofstream file(path);
    if (!file) {
        print::errorln("Failed to open file for saving: ", path);
        return false;
    }
    file << "LIFE_CPP_SAVE " << VERSION << '\n'
         << std::quoted(player.name) << '\n'
         << player.age << ' ' << player.health << ' ' << player.happiness << ' ' << player.money << ' '
         << player.social << ' ' << std::quoted(player.job) << ' ' << player.married << ' ' << player.children << ' '
         << player.ownsHouse << ' ' << player.retired << '\n';

    file.close();
    if (!file) {
        print::errorln("Failed to write save file: ", path);
        return false;
    }
    return true;
}

bool Save::loadGame(Player &player, const std::string &path) {
    std::ifstream file(path);
    if (!file) {
        print::errorln("Failed to open save file: ", path);
        return false;
    }

    std::string header;
    file >> header;
    if (header != "LIFE_CPP_SAVE") {
        print::errorln("Invalid save file: ", path);
        return false;
    }

    int version = 0;
    if (!(file >> version)) {
        print::errorln("Invalid save file version: ", path);
        return false;
    }
    if (version != VERSION) {
        print::errorln("Unsupported save file version: ", version);
        return false;
    }

    Player loadedPlayer(player.name);
    file >> std::quoted(loadedPlayer.name)
         >> loadedPlayer.age >> loadedPlayer.health >> loadedPlayer.happiness >> loadedPlayer.money
         >> loadedPlayer.social >> std::quoted(loadedPlayer.job) >> loadedPlayer.married >> loadedPlayer.children
         >> loadedPlayer.ownsHouse >> loadedPlayer.retired;

    if (!file) {
        print::errorln("Failed to read save file: ", path);
        return false;
    }
    player = std::move(loadedPlayer);
    return true;
}
