Scope: Otari Encounter Roster

This program runs the crypt fight from Menace Under Otari: three pregenerated heroes against four skeleton guards and a zombie shambler. It rolls initiative, sorts everyone into turn order, and runs the combat one round at a time from a menu.

Roster

| Name | Side | Stat block source |
|---|---|---|
| Merisiel | Hero | Merisiel pregen character sheet, p. 2 |
| Kyra | Hero | Kyra pregen character sheet, p. 2 |
| Ezren | Hero | Ezren pregen character sheet, p. 2 |
| Skeleton Guard 1 | Monster | Game Master's Guide, p. 9 |
| Skeleton Guard 2 | Monster | Game Master's Guide, p. 9 |
| Skeleton Guard 3 | Monster | Game Master's Guide, p. 9 |
| Skeleton Guard 4 | Monster | Game Master's Guide, p. 9 |
| Zombie Shambler | Monster | Game Master's Guide, p. 9 |

Total: 8 combatants (3 heroes, 5 monsters), under the 10 combatant limit.

## Classes

- `Combatant`: abstract base class. Holds the stats every fighter shares and handles attacking, taking damage, and rolling initiative. Declares `take_turn` and `describe` as pure virtual functions and has a virtual destructor.
- `Hero`: inherits from `Combatant`. On its turn it attacks the living monster with the lowest current HP.
- `Monster`: inherits from `Combatant`. On its turn it attacks the first living hero in turn order.

## Out of scope

These are left out on purpose:

- Range and positioning (there's no map, so anyone can attack anyone)
- Spells
- Skills
- Items
- Critical hits (a natural 20 is treated like any other roll)
- Conditions
- Extra damage riders like sneak attack and persistent damage
- Resistances, immunities, and weaknesses (the skeletons' and zombie's special undead rules)
- Multiple actions per turn (every combatant makes exactly one attack per turn)
- Rolled damage dice (damage is a flat average, see analysis.md)
- Healing, XP, and leveling up
- File input (the roster is hard-coded in main)
