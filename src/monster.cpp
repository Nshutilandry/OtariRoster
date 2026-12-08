#include "monster.h"
#include <iomanip>
#include <iostream>

Monster::Monster(const std::string& name, int max_hp, int armor_class,
                 int attack_bonus, int damage, int initiative_modifier)
    : Combatant(name, "Monster", max_hp, armor_class, attack_bonus, damage,
                initiative_modifier) {}