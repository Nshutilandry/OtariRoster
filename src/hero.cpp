#include "hero.h"
#include <iomanip>
#include <iostream>

Hero::Hero(const std::string& name, int max_hp, int armor_class,
           int attack_bonus, int damage, int initiative_modifier)
    : Combatant(name, "Hero", max_hp, armor_class, attack_bonus, damage,
                initiative_modifier) {}


void Hero::take_turn(Combatant* roster[], int count) {
    Combatant* target = nullptr;

    for (int i = 0; i < count; i++) {
        if (roster[i]->get_side() == "Monster" && roster[i]->is_alive()) {
            if (target == nullptr ||
                roster[i]->get_current_hp() < target->get_current_hp()) {
                target = roster[i];
            }
        }
    }

    if (target != nullptr) {
        attack(target);
    }
}


void Hero::describe() const {
    std::cout << std::left << std::setw(18) << name << std::setw(9) << "Hero"
              << "HP: " << std::setw(4) << current_hp << "AC: " << armor_class
              << '\n';
}