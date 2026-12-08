#ifndef COMBATANT_H
#define COMBATANT_H

#include <string>

class Combatant {
protected:
    std::string name;
    std::string side;
    int max_hp;
    int current_hp;
    int armor_class;
    int attack_bonus;
    int damage;
    int initiative_modifier;
    int initiative;

public:
    Combatant(const std::string& name, const std::string& side, int max_hp,
              int armor_class, int attack_bonus, int damage,
              int initiative_modifier);
    virtual ~Combatant();

    virtual void take_turn(Combatant* roster[], int count) = 0;
    virtual void describe() const = 0;

    bool is_alive() const;
    void take_damage(int amount);
    void roll_initiative();
    void attack(Combatant* target);

    std::string get_name() const;
    std::string get_side() const;
    int get_initiative() const;
    int get_current_hp() const;
};

#endif
