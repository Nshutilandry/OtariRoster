#ifndef ROSTER_H
#define ROSTER_H

#include <string>
#include "combatant.h"

int roll_d20();
void sort_by_initiative(Combatant* roster[], int count);
int find_by_name(Combatant* roster[], int count, const std::string& name);
void run_round(Combatant* roster[], int count);
bool combat_over(Combatant* roster[], int count);
std::string winning_side(Combatant* roster[], int count);
void print_roster(Combatant* roster[], int count);

#endif
