#ifndef MONSTER_H
#define MONSTER_H

#include <string>
#include "combatant.h"

class Monster : public Combatant {
public:
    Monster(const std::string& name, int max_hp, int armor_class,
            int attack_bonus, int damage, int initiative_modifier);

    void take_turn(Combatant* roster[], int count) override;
    void describe() const override;
};

#endif
