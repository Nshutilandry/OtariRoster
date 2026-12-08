#ifndef HERO_H
#define HERO_H

#include <string>
#include "combatant.h"

class Hero : public Combatant {
public:
    Hero(const std::string& name, int max_hp, int armor_class,
         int attack_bonus, int damage, int initiative_modifier);

    void take_turn(Combatant* roster[], int count) override;
    void describe() const override;
};

#endif
