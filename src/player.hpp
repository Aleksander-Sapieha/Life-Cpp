#pragma once

// Standard includes
#include <string>

class Player {
public:
    std::string name;
    int age;
    int health;
    int happiness;
    int money;
    int social;
    std::string job;
    bool married;
    int children;
    bool ownsHouse;
    bool retired;

    Player(std::string n);

    void showStatus();

    bool isAlive();
};