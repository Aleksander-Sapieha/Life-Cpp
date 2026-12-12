#pragma once

//Standard includes
#include <string>

// Custom includes
#include "player.hpp"

#ifndef VERSION
#define VERSION 1
#endif

#define SAVE_PATH "save.dat"

bool get_save_exists();

bool get_save_name(std::string &filename);

namespace Save {
    bool saveGame(Player &player, const std::string &path);
    bool loadGame(Player &player, const std::string &path);
}