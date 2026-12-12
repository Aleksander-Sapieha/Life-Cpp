#include <string>

#include "player.hpp"
#include "print.hpp"

Player::Player(std::string n) {
    name = n;
    age = 18;
    health = 100;
    happiness = 50;
    money = 100;
    social = 50;
    job = "Unemployed";
    married = false;
    children = 0;
    ownsHouse = false;
    retired = false;
}

void Player::showStatus() {
    print::println("\n--- Status ---");
    print::println("Name: ", name);
    print::println("Age: ", age);
    print::println("Health: ", health);
    print::println("Happiness: ", happiness);
    print::println("Money: $", money);
    print::println("Social: ", social);
    print::println("Job: ", job);
    print::println("Married: ", (married ? "Yes" : "No"));
    print::println("Children: ", children);
    print::println("Owns House: ", (ownsHouse ? "Yes" : "No"));
    print::println("Retired: ", (retired ? "Yes" : "No"));
}

bool Player::isAlive() {
    return health > 0 && happiness > 0;
}