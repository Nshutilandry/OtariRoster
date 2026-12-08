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


void Combatant::attack(Combatant* target) {
    int roll = roll_d20();
    int total = roll + attack_bonus;

    std::cout << name << " attacks " << target->name << ": rolled " << roll
              << " + " << attack_bonus << " = " << total << " vs AC "
              << target->armor_class << ": ";

    if (total >= target->armor_class) {
        target->take_damage(damage);
        std::cout << "HIT for " << damage << " damage (" << target->name
                  << " HP: " << target->current_hp << ")\n";
    } else {
        std::cout << "MISS\n";
    }
}


std::string Combatant::get_name() const {
    return name;
}

std::string Combatant::get_side() const {
    return side;
}

int Combatant::get_initiative() const {
    return initiative;
}

int Combatant::get_current_hp() const {
    return current_hp;
}