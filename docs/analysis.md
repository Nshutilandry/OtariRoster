# Analysis: Otari Encounter Roster

## Classes and data

### Combatant (abstract base class)

All data members are `protected` so `Hero` and `Monster` can use them.

| Data member | Type | Where the value comes from |
|---|---|---|
| `name` | `std::string` | Name on the stat block |
| `side` | `std::string` | Not on the stat block. Set to `"Hero"` or `"Monster"` by the derived class constructor |
| `max_hp` | `int` | HP on the stat block |
| `current_hp` | `int` | Starts equal to `max_hp`, goes down when hit |
| `armor_class` | `int` | AC on the stat block |
| `attack_bonus` | `int` | Attack modifier of the primary Strike |
| `damage` | `int` | Average damage of the primary Strike (conversion below) |
| `initiative_modifier` | `int` | Perception modifier |
| `initiative` | `int` | Not on the stat block. Rolled at runtime: d20 + `initiative_modifier` |

### Hero and Monster

Neither class adds any data members. Both use the ones they inherit from `Combatant`. The only differences are who they target in `take_turn` and what `describe` prints.

### Combatant values and damage conversion

Damage formula for N dice of M sides plus bonus B: `(N * (M + 1)) / 2 + B` with integer division. Integer division drops the .5, so a d6 averages 3 instead of 3.5.

| Combatant | Side | Max HP | AC | Primary Strike | Attack bonus | Strike damage | Conversion | `damage` | Perception |
|---|---|---|---|---|---|---|---|---|---|
| Merisiel | Hero | 15 | 18 | rapier | +7 | 1d6+4 | (1 * 7) / 2 + 4 = 3 + 4 | 7 | +7 |
| Kyra | Hero | 21 | 16 | scimitar | +4 | 1d6+1 | (1 * 7) / 2 + 1 = 3 + 1 | 4 | +7 |
| Ezren | Hero | 16 | 15 | crossbow | +5 | 1d8 | (1 * 9) / 2 + 0 = 4 + 0 | 4 | +4 |
| Skeleton Guard (x4) | Monster | 4 | 16 | claw | +6 | 1d4+2 | (1 * 5) / 2 + 2 = 2 + 2 | 4 | +2 |
| Zombie Shambler | Monster | 20 | 12 | fist | +7 | 1d6+3 | (1 * 7) / 2 + 3 = 3 + 3 | 6 | +0 |

Ezren's sheet lists three weapons. I picked the crossbow as his primary Strike because it ties the dagger for the best attack bonus (+5) and does twice the damage (4 vs 2). Range is out of scope, so a ranged weapon works the same as a melee one here.

## Function interfaces

The roster is passed as `Combatant* roster[]` along with `count`, the number of combatants in it.

### Combatant

| Function | Returns | Virtual? | Purpose |
|---|---|---|---|
| `Combatant(const std::string& name, const std::string& side, int max_hp, int armor_class, int attack_bonus, int damage, int initiative_modifier)` | (constructor) | no | Sets every stat, sets `current_hp` to `max_hp`, and sets `initiative` to 0. |
| `~Combatant()` | (destructor) | **virtual** | Makes sure deleting a `Hero` or `Monster` through a `Combatant*` runs the right destructor. |
| `take_turn(Combatant* roster[], int count)` | `void` | **pure virtual** | Picks a target from the roster and attacks it. |
| `describe() const` | `void` | **pure virtual** | Prints the combatant's name, side, current HP, and AC. |
| `is_alive() const` | `bool` | no | Returns true if `current_hp` is greater than 0. |
| `take_damage(int amount)` | `void` | no | Subtracts `amount` from `current_hp` without letting it go below 0. |
| `roll_initiative()` | `void` | no | Sets `initiative` to a d20 roll plus `initiative_modifier`. |
| `attack(Combatant* target)` | `void` | no | Rolls d20 + `attack_bonus`, hits if the total is at least the target's AC, and prints the attack line. |
| `get_name() const` | `std::string` | no | Returns `name`. |
| `get_side() const` | `std::string` | no | Returns `side`. |
| `get_initiative() const` | `int` | no | Returns `initiative`. |
| `get_current_hp() const` | `int` | no | Returns `current_hp`. |

### Hero

| Function | Returns | Virtual? | Purpose |
|---|---|---|---|
| `Hero(const std::string& name, int max_hp, int armor_class, int attack_bonus, int damage, int initiative_modifier)` | (constructor) | no | Calls the `Combatant` constructor with side set to `"Hero"`. |
| `take_turn(Combatant* roster[], int count)` | `void` | **override** | Finds the living monster with the lowest `current_hp` and attacks it. |
| `describe() const` | `void` | **override** | Prints the name, "Hero", current HP, and AC. |

### Monster

| Function | Returns | Virtual? | Purpose |
|---|---|---|---|
| `Monster(const std::string& name, int max_hp, int armor_class, int attack_bonus, int damage, int initiative_modifier)` | (constructor) | no | Calls the `Combatant` constructor with side set to `"Monster"`. |
| `take_turn(Combatant* roster[], int count)` | `void` | **override** | Finds the first living hero in roster order and attacks it. |
| `describe() const` | `void` | **override** | Prints the name, "Monster", current HP, and AC. |

### Free functions

| Function | Returns | Purpose |
|---|---|---|
| `roll_d20()` | `int` | Returns a random number from 1 to 20 using `std::rand`. |
| `sort_by_initiative(Combatant* roster[], int count)` | `void` | Sorts the roster from highest to lowest initiative with a stable insertion sort. |
| `find_by_name(Combatant* roster[], int count, const std::string& name)` | `int` | Linear search that returns the index of the matching name, or -1 if there's no match. |
| `run_round(Combatant* roster[], int count)` | `void` | Gives every living combatant one turn, in roster order. |
| `combat_over(Combatant* roster[], int count)` | `bool` | Returns true if either side has no living combatants left. |
| `print_roster(Combatant* roster[], int count)` | `void` | Calls `describe()` on every combatant through its base class pointer. |
| `main()` | `int` | Builds the roster, seeds `std::rand` with 1437, rolls initiative, sorts, and runs the menu loop. |


## ★ Sort and search selection

### Sort: insertion sort

I'm using insertion sort for `sort_by_initiative`. It makes the most sense to me and it's easy to change if I need to. The roster is only 8 combatants and can't go over 10, so speed isn't really an issue. Faster sorts like merge sort only pay off on big arrays, and at this size insertion sort finishes almost instantly.

Insertion sort is also stable, which this program needs. If two combatants roll the same initiative, they have to stay in the order they were added to the roster. For example, if Merisiel and Skeleton Guard 1 both roll 15, Merisiel stays ahead because she was added first. Insertion sort only moves a combatant past another one if its initiative is strictly lower (`<`, not `<=`), so tied combatants never swap.

**Worst case:** n(n-1)/2 comparisons. This happens when the roster starts in exactly the wrong order (lowest initiative first), so every combatant has to move all the way to the front. For my 8 combatants that's 8 * 7 / 2 = 28 comparisons, and at the 10 combatant limit it's 45.

### Search: linear search

`find_by_name` uses linear search. It checks each combatant from the start until the name matches, and returns -1 if it never does.

Binary search doesn't work here. It checks the middle element and throws away half the array each time, but that only works if the array is sorted by the thing you're searching for. My roster is sorted by initiative, not by name, so the names are in no particular order, and the middle name doesn't tell you which half to keep. To use binary search I'd have to sort by name, which would mess up the turn order the combat depends on. With only 8 combatants, checking every one is fast anyway.

**Worst case:** n comparisons. This happens when the name is last in the roster or isn't in it at all. For my 8 combatants that's 8 comparisons, and 10 at the limit.
