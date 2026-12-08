#include "combatant.h"
#include "roster.h"
#include <iostream>

Combatant::Combatant(const std::string& name, const std::string& side,
                     int max_hp, int armor_class, int attack_bonus,
                     int damage, int initiative_modifier)
    : name(name), side(side), max_hp(max_hp), current_hp(max_hp),
      armor_class(armor_class), attack_bonus(attack_bonus), damage(damage),
      initiative_modifier(initiative_modifier), initiative(0) {}

Combatant::~Combatant() {}


bool Combatant::is_alive() const {
    return current_hp > 0;
}


void Combatant::take_damage(int amount) {
    current_hp = current_hp - amount;
    if (current_hp < 0) {
        current_hp = 0;
    }
}


void Combatant::roll_initiative() {
    initiative = roll_d20() + initiative_modifier;
}