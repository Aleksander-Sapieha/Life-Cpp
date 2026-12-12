// Standard includes
#include <iostream>
#include <fstream>
#include <string>
#include <cstdlib>
#include <sourceguy/print.hpp>
#include <sourceguy/input.hpp>
#include <sourceguy/terminal.hpp>

// Custom includes
#include "player.hpp"
#include "save.hpp"

void randomEvent(Player &p) {
    int event = rand() % 5;
    switch(event) {
        case 0:
            terminal::set_color(TERMINAL_COLOR_GREEN);
            print::println("You found a small gift! Money +10, Happiness +5");
            p.money += 10; p.happiness += 5;
            terminal::set_color(TERMINAL_COLOR_DEFAULT);
            break;
        case 1:
            terminal::set_color(TERMINAL_COLOR_RED);
            print::println("You caught a cold. Health -10, Happiness -5");
            p.health -= 10; p.happiness -= 5;
            terminal::set_color(TERMINAL_COLOR_DEFAULT);
            break;
        case 2:
            terminal::set_color(TERMINAL_COLOR_BLUE);
            print::println("Your friend invited you out. Social +10, Happiness +10, Money -5");
            p.social += 10; p.happiness += 10; p.money -= 5;
            terminal::set_color(TERMINAL_COLOR_DEFAULT);
            break;
        case 3:
            terminal::set_color(TERMINAL_COLOR_RED);
            print::println("Unexpected car repair! Money -20, Happiness -5");
            p.money -= 20; p.happiness -= 5;
            terminal::set_color(TERMINAL_COLOR_DEFAULT);
            break;
        case 4:
            terminal::set_color(TERMINAL_COLOR_GREEN);
            print::println("You exercised and ate healthy today. Health +10, Happiness +5");
            p.health += 10; p.happiness += 5;
            terminal::set_color(TERMINAL_COLOR_DEFAULT);
            break;
    }

    // Keep stats in bounds
    if(p.health > 100) p.health = 100;
    if(p.happiness > 100) p.happiness = 100;
    if(p.social > 100) p.social = 100;
    if(p.health < 0) p.health = 0;
    if(p.happiness < 0) p.happiness = 0;
    if(p.social < 0) p.social = 0;
}

void chooseAction(Player &p) {
    terminal::set_text_style(TERMINAL_TEXT_BOLD);
    print::println("\nWhat do you want to do today?");
    terminal::set_text_style(TERMINAL_TEXT_DEFAULT);
    print::println("1. Work");
    print::println("2. Relax");
    print::println("3. Exercise");
    print::println("4. Socialize");
    print::println("5. Look for a job");
    print::println("6. Buy a house");
    std::string choice;
    choice = input::get_input("> ");

        if(choice == "1") {
            if(p.job == "Unemployed") {
                terminal::clear_terminal();
                terminal::set_color(TERMINAL_COLOR_RED);
                print::println("You are unemployed, cannot work.");
                terminal::set_color(TERMINAL_COLOR_DEFAULT);
            }

            else {
                terminal::clear_terminal();
                terminal::set_color(TERMINAL_COLOR_GREEN);
                print::println("You worked at your job. Money +50, Happiness -10, Health -5");
                p.money += 50; p.happiness -= 10; p.health -= 5;
                terminal::set_color(TERMINAL_COLOR_DEFAULT);
            }

        } else if(choice == "2") {
            terminal::clear_terminal();
            terminal::set_color(TERMINAL_COLOR_GREEN);
            print::println("You relaxed. Happiness +15, Health +5");
            p.happiness += 15; p.health += 5; p.social -= 5;
            terminal::set_color(TERMINAL_COLOR_DEFAULT);

        } else if(choice == "3") {
            terminal::clear_terminal();
            terminal::set_color(TERMINAL_COLOR_GREEN);
            print::println("You exercised. Health +15, Happiness +5");
            p.health += 15; p.happiness += 5;
            terminal::set_color(TERMINAL_COLOR_DEFAULT);

        } else if(choice == "4") {
            terminal::clear_terminal();
            terminal::set_color(TERMINAL_COLOR_BLUE);
            print::println("You socialized. Social +20, Happiness +10, Money -10");
            p.social += 20; p.happiness += 10; p.money -= 10;
            terminal::set_color(TERMINAL_COLOR_DEFAULT);

        } else if(choice == "5") {
            terminal::clear_terminal();
            print::println("Choose a job:\n1. Engineer (Money +70/day)\n2. Artist (Money +30/day, Happiness +10)\n3. Teacher (Money +40/day, Social +10)");
            std::string jobChoice;
            jobChoice = input::get_input("> ");
            if(jobChoice == "1") p.job = "Engineer";
            else if(jobChoice == "2") p.job = "Artist";
            else if(jobChoice == "3") p.job = "Teacher";
            else print::println("Invalid choice.");

        } else if(choice == "6") {
            terminal::clear_terminal();
            if(!p.ownsHouse && p.money >= 100) {
                print::println("You bought a house! Money -100, Happiness +20");
                p.ownsHouse = true; p.money -= 100; p.happiness += 20;
            } else if(p.ownsHouse) {
                print::println("You already own a house.");
            } else {
                print::println("Not enough money to buy a house.");
            }

        } else if(choice == "7") {
            terminal::clear_terminal();
                if(p.married) {
                    terminal::set_color(TERMINAL_COLOR_YELLOW);
                    print::println("You had a child! Happiness +20, Social +10, Money -20");
                    p.children += 1; p.happiness += 20; p.social += 10; p.money -= 20;
                    terminal::set_color(TERMINAL_COLOR_DEFAULT);
                } else {
                    terminal::set_color(TERMINAL_COLOR_RED);
                    print::println("You must be married to have a child.");
                    terminal::set_color(TERMINAL_COLOR_DEFAULT);
                }

        } else {
            terminal::clear_terminal();
            terminal::set_color(TERMINAL_COLOR_CYAN);
            print::println("You did nothing today.");
            terminal::set_color(TERMINAL_COLOR_DEFAULT);
    }

    // Keep stats in bounds
    if(p.health > 100) p.health = 100;
    if(p.happiness > 100) p.happiness = 100;
    if(p.social > 100) p.social = 100;
    if(p.health < 0) p.health = 0;
    if(p.happiness < 0) p.happiness = 0;
    if(p.social < 0) p.social = 0;
}

int main(int argc, char **argv) {
    std::string savePath;
    const bool savePathAvailable = get_save_name(savePath);
    std::string playerName;
    Player player(playerName);
    const bool hasSave = savePathAvailable && get_save_exists();
    if(hasSave) {
        if (!Save::loadGame(player, savePath)) {
            return 1;
        }
    }
    if (!hasSave || !player.isAlive() || player.age > 100) {
        if (hasSave) {
            print::println("The saved game has ended. Starting a new game.");
        }
        print::println("Enter your name:");
        playerName = input::get_input("> ");
        player = Player(playerName);
    }
    if(savePathAvailable && !Save::saveGame(player, savePath)) {
        return 1;
    }

    while(player.isAlive() && player.age <= 100) {
        player.showStatus();
        randomEvent(player);
        chooseAction(player);

        // Retire at 65
        if(player.age >= 65 && !player.retired) {
            terminal::set_color(TERMINAL_COLOR_YELLOW);
            print::println("You have reached retirement age. You are now retired.");
            terminal::set_color(TERMINAL_COLOR_DEFAULT);
            player.retired = true;
            player.job = "Retired";
        }

        player.age += 1;
        if(savePathAvailable && !Save::saveGame(player, savePath)) {
            return 1;
        }
    }
    terminal::set_color(TERMINAL_COLOR_RED);
    print::println("Game Over! ", player.name, " lived until age ", player.age);
    terminal::set_color(TERMINAL_COLOR_DEFAULT);
    print::println("Final Stats: Happiness", player.happiness, "Health", player.health, \
        "Money $", player.money, "Social", player.social, "Children", player.children, \
        "House", player.ownsHouse ? "Yes" : "No", "Retired", player.retired ? "Yes" : "No");

    return 0;
}