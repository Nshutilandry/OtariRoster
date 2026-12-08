#include <iostream>
#include <string>
#include <cstdlib>
#include "hero.h"
#include "monster.h"
#include "roster.h"

const int max_combatants = 10;
const unsigned int random_seed = 1437;

int main() {
    std::srand(random_seed);

    // Stats from the stat blocks; see docs/analysis.md.
    // Order: name, max HP, AC, attack bonus, damage, initiative modifier
    Combatant* roster[max_combatants];
    int count = 0;
    roster[count++] = new Hero("Merisiel", 15, 18, 7, 7, 7);
    roster[count++] = new Hero("Kyra", 21, 16, 4, 4, 7);
    roster[count++] = new Hero("Ezren", 16, 15, 5, 4, 4);
    roster[count++] = new Monster("Skeleton Guard 1", 4, 16, 6, 4, 2);
    roster[count++] = new Monster("Skeleton Guard 2", 4, 16, 6, 4, 2);
    roster[count++] = new Monster("Skeleton Guard 3", 4, 16, 6, 4, 2);
    roster[count++] = new Monster("Skeleton Guard 4", 4, 16, 6, 4, 2);
    roster[count++] = new Monster("Zombie Shambler", 20, 12, 7, 6, 0);

    for (int i = 0; i < count; i++) {
        roster[i]->roll_initiative();
    }
    sort_by_initiative(roster, count);

    int round_number = 0;
    bool running = true;

    while (running) {
        std::cout << "\n1. Print roster (in initiative order)\n"
                  << "2. Run one combat round\n"
                  << "3. Find a combatant by name\n"
                  << "4. Quit\n"
                  << "Choice: ";

        std::string choice;
        if (!std::getline(std::cin, choice)) {
            break;  // input closed, quit instead of looping forever
        }

        if (choice == "1") {
            print_roster(roster, count);
        } else if (choice == "2") {
            if (combat_over(roster, count)) {
                std::cout << "Combat is already over. The " << winning_side(roster, count)
                          << " side won.\n";
            } else {
                round_number = round_number + 1;
                std::cout << "\n--- Round " << round_number << " ---\n";
                run_round(roster, count);
                if (combat_over(roster, count)) {
                    std::cout << "\nThe " << winning_side(roster, count)
                              << " side wins!\n";
                }
            }
        } else if (choice == "3") {
            std::cout << "Enter the exact name: ";
            std::string name;
            std::getline(std::cin, name);
            int index = find_by_name(roster, count, name);
            if (index == -1) {
                std::cout << "No combatant named \"" << name << "\" was found.\n";
            } else {
                roster[index]->describe();
            }
        } else if (choice == "4") {
            running = false;
        } else {
            std::cout << "Invalid choice. Enter 1, 2, 3, or 4.\n";
        }
    }

    for (int i = 0; i < count; i++) {
        delete roster[i];
    }
    return 0;
}