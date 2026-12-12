// Standard includes
#include <iostream>
#include <fstream>
#include <string>
#include <cstdlib>

// Custom includes
#include "utils.hpp"
#include "player.hpp"
#include "save.hpp"
#include "print.hpp"
#include "input.hpp"

inline bool exists (const std::string& name) {
    if (FILE *file = fopen(name.c_str(), "r")) {
        fclose(file);
        return true;
    } else {
        return false;
    }   
}


void randomEvent(Player &p) {
    int event = rand() % 5;
    switch(event) {
        case 0:
            print::println("You found a small gift! Money +10, Happiness +5");
            p.money += 10; p.happiness += 5;
            break;
        case 1:
            print::println("You caught a cold. Health -10, Happiness -5");
            p.health -= 10; p.happiness -= 5;
            break;
        case 2:
            print::println("Your friend invited you out. Social +10, Happiness +10, Money -5");
            p.social += 10; p.happiness += 10; p.money -= 5;
            break;
        case 3:
            print::println("Unexpected car repair! Money -20, Happiness -5");
            p.money -= 20; p.happiness -= 5;
            break;
        case 4:
            print::println("You exercised and ate healthy today. Health +10, Happiness +5");
            p.health += 10; p.happiness += 5;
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
    print::println("\nWhat do you want to do today?");
    print::println("1. Work");
    print::println("2. Relax");
    print::println("3. Exercise");
    print::println("4. Socialize");
    print::println("5. Look for a job");
    print::println("6. Buy a house");
    int choice;
    std::cin >> choice;

    switch(choice) {
        case 1:
            if(p.job == "Unemployed") {
                #ifdef CLEAR
                    system(CLEAR);
                #endif
                print::println("You are unemployed, cannot work.");
            }

            else {
                #ifdef CLEAR
                    system(CLEAR);
                #endif
                print::println("You worked at your job. Money +50, Happiness -10, Health -5");
                p.money += 50; p.happiness -= 10; p.health -= 5;
            }
            break;
        case 2:
            #ifdef CLEAR
                system(CLEAR);
            #endif
            print::println("You relaxed. Happiness +15, Health +5");
            p.happiness += 15; p.health += 5; p.social -= 5;
            break;

        case 3:
            #ifdef CLEAR
                system(CLEAR);
            #endif
            print::println("You exercised. Health +15, Happiness +5");
            p.health += 15; p.happiness += 5;
            break;

        case 4:
            #ifdef CLEAR
                system(CLEAR);
            #endif
            print::println("You socialized. Social +20, Happiness +10, Money -10");
            p.social += 20; p.happiness += 10; p.money -= 10;
            break;

        case 5:
            #ifdef CLEAR
                system(CLEAR);
            #endif
            print::println("Choose a job:\n1. Engineer (Money +70/day)\n2. Artist (Money +30/day, Happiness +10)\n3. Teacher (Money +40/day, Social +10)");
            int jobChoice;
            jobChoice = input::getInput<int>("> ");
            switch(jobChoice) {
                case 1: p.job = "Engineer"; break;
                case 2: p.job = "Artist"; break;
                case 3: p.job = "Teacher"; break;
                default: print::println("Invalid choice."); break;
            }
            break;

        case 6:
            #ifdef CLEAR
                system(CLEAR);
            #endif
            if(!p.ownsHouse && p.money >= 100) {
                print::println("You bought a house! Money -100, Happiness +20");
                p.ownsHouse = true; p.money -= 100; p.happiness += 20;
            } else if(p.ownsHouse) {
                print::println("You already own a house.");
            } else {
                print::println("Not enough money to buy a house.");
            }
            break;

            case 7:
                #ifdef CLEAR
                    system(CLEAR);
                #endif
                if(p.married) {
                    print::println("You had a child! Happiness +20, Social +10, Money -20");
                    p.children += 1; p.happiness += 20; p.social += 10; p.money -= 20;
                } else {
                    print::println("You must be married to have a child.");
                }
            break;

        default:
            #ifdef CLEAR
                system(CLEAR);
            #endif
            print::println("You did nothing today.");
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
        playerName = input::getInput<std::string>("> ");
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
            print::println("You have reached retirement age. You are now retired.");
            player.retired = true;
            player.job = "Retired";
        }

        player.age += 1;
        if(savePathAvailable && !Save::saveGame(player, savePath)) {
            return 1;
        }
    }

    print::println("\nGame Over! {} lived until age {}.", player.name, player.age);
    print::println("Final Stats: Happiness {}, Health {}, Money ${}, Social {}, Children {}, House {}",
         player.happiness, player.health, player.money, player.social, player.children,
         player.ownsHouse ? "Yes" : "No");

    return 0;
}