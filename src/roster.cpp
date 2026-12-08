#include "roster.h"
#include <cstdlib>

int roll_d20() {
    return std::rand() % 20 + 1;
}

void sort_by_initiative(Combatant* roster[], int count) {
    for (int i = 1; i < count; i++) {
        Combatant* key = roster[i];
        int j = i - 1;

        // Strictly less than keeps tied combatants in roster order (stable).
        while (j >= 0 && roster[j]->get_initiative() < key->get_initiative()) {
            roster[j + 1] = roster[j];
            j = j - 1;
        }
        roster[j + 1] = key;
    }
}

int find_by_name(Combatant* roster[], int count, const std::string& name) {
    for (int i = 0; i < count; i++) {
        if (roster[i]->get_name() == name) {
            return i;
        }
    }
    return -1;
}

void run_round(Combatant* roster[], int count) {
    for (int i = 0; i < count; i++) {
        if (roster[i]->is_alive()) {
            roster[i]->take_turn(roster, count);
        }
    }
}