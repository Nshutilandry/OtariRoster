#include "monster.h"
#include <iomanip>
#include <iostream>

Monster::Monster(const std::string& name, int max_hp, int armor_class,
                 int attack_bonus, int damage, int initiative_modifier)
    : Combatant(name, "Monster", max_hp, armor_class, attack_bonus, damage,
                initiative_modifier) {}


void Monster::take_turn(Combatant* roster[], int count) {
    for (int i = 0; i < count; i++) {
        if (roster[i]->get_side() == "Hero" && roster[i]->is_alive()) {
            attack(roster[i]);
            return;
        }
    }
}