#include <string>
#include <print>

#include "player.hpp"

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
    std::println("\n--- Status ---");
    std::println("Name: {}", name);
    std::println("Age: {}", age);
    std::println("Health: {}", health);
    std::println("Happiness: {}", happiness);
    std::println("Money: ${}", money);
    std::println("Social: {}", social);
    std::println("Job: {}", job);
    std::println("Married: {}", (married ? "Yes" : "No"));
    std::println("Children: {}", children);
    std::println("Owns House: {}", (ownsHouse ? "Yes" : "No"));
    std::println("Retired: {}", (retired ? "Yes" : "No"));
}

bool Player::isAlive() {
    return health > 0 && happiness > 0;
}