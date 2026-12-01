# Class Diagram

```mermaid
classDiagram
    direction TB
    class Combatant {
        <<abstract>>
        #string name
        #string side
        #int max_hp
        #int current_hp
        #int armor_class
        #int attack_bonus
        #int damage
        #int initiative_modifier
        #int initiative
        +Combatant(string name, string side, int max_hp, int armor_class, int attack_bonus, int damage, int initiative_modifier)
        +virtual ~Combatant()
        +virtual take_turn(Combatant* roster[], int count)* void = 0
        +virtual describe()* void const = 0
        +is_alive() bool const
        +take_damage(int amount) void
        +roll_initiative() void
        +attack(Combatant* target) void
        +get_name() string const
        +get_side() string const
        +get_initiative() int const
        +get_current_hp() int const
    }
    class Hero {
        +Hero(string name, int max_hp, int armor_class, int attack_bonus, int damage, int initiative_modifier)
        +take_turn(Combatant* roster[], int count) void override
        +describe() void const override
    }
    class Monster {
        +Monster(string name, int max_hp, int armor_class, int attack_bonus, int damage, int initiative_modifier)
        +take_turn(Combatant* roster[], int count) void override
        +describe() void const override
    }
    Combatant <|-- Hero
    Combatant <|-- Monster
```

**Key:**

- `#` = protected, `+` = public
- `virtual` = virtual function. `= 0` (also shown in italics) = pure virtual, which makes `Combatant` abstract
- `override` = the derived class's version of a pure virtual function
- Arrow with a hollow triangle = inheritance (`Hero` and `Monster` both inherit from `Combatant`)
