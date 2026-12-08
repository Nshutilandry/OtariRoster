# GDB Log

Built with debug symbols:

```
cmake -S . -B build -DCMAKE_BUILD_TYPE=Debug
cmake --build build
```

## Session 1: Checking that a Combatant* points to the real derived type

**Goal:** Verify that the roster holds `Combatant*` pointers but each one is really a `Hero` or `Monster` underneath, and that `run_round` runs the right `take_turn` without checking the type.

I typed `run` and picked option 2 at the menu, so the program stopped at the start of round 1.

**Commands and output:**

```
Reading symbols from ./build/otari_roster...
(gdb) break run_round
Breakpoint 1 at 0x5268: file /home/inshuti-landry/OtariRoster/src/roster.cpp, line 32.
(gdb) run
Starting program: /home/inshuti-landry/OtariRoster/build/otari_roster

This GDB supports auto-downloading debuginfo from the following URLs:
  <https://debuginfod.ubuntu.com>
Enable debuginfod for this session? (y or [n]) y
Debuginfod has been enabled.
To make this setting permanent, add 'set debuginfod enabled on' to .gdbinit.
Downloading separate debug info for /lib/aarch64-linux-gnu/libstdc++.so.6
[Thread debugging using libthread_db enabled]
Using host libthread_db library "/lib/aarch64-linux-gnu/libthread_db.so.1".

1. Print roster (in initiative order)
2. Run one combat round
3. Find a combatant by name
4. Quit
Choice: 2

--- Round 1 ---

Breakpoint 1, run_round (roster=0xffffffffefd8, count=8)
    at /home/inshuti-landry/OtariRoster/src/roster.cpp:32
32          for (int i = 0; i < count; i++) {
(gdb) print roster[0]
$1 = (Combatant *) 0xaaaaaaad35d0
(gdb) set print object o
"on" or "off" expected.
(gdb) set print object on
(gdb) print roster[0]
$2 = (Monster *) 0xaaaaaaad35d0
(gdb) print *roster[0]
$3 = (Monster) {<Combatant> = {
    _vptr.Combatant = 0xaaaaaaabfc10 <vtable for Monster+16>,
    name = "Skeleton Guard 4", side = "Monster", max_hp = 4, current_hp = 4,
    armor_class = 16, attack_bonus = 6, damage = 4, initiative_modifier = 2,
    initiative = 22}, <No data fields>}
(gdb) print roster[1]
$4 = (Hero *) 0xaaaaaaad3390
(gdb) next
33              if (roster[i]->is_alive()) {
(gdb) next
34                  roster[i]->take_turn(roster, count);
(gdb) step
Monster::take_turn (this=0xaaaaaaad35d0, roster=0xffffffffefd8, count=8)
    at /home/inshuti-landry/OtariRoster/src/monster.cpp:11
11      void Monster::take_turn(Combatant* roster[], int count) {
(gdb) quit
A debugging session is active.

        Inferior 1 [process 1016589] will be killed.

Quit anyway? (y or n) y
```

**What the debugger showed:** Before `set print object on`, `roster[0]` printed as a `Combatant *` at address `0xaaaaaaad35d0`. After turning it on, the same address printed as a `Monster *`. Printing the object showed `vtable for Monster` and Skeleton Guard 4's stats (4 HP, AC 16, initiative 22, which is why it goes first). `roster[1]` printed as a `Hero *`, which is Ezren. After two `next`s to reach the `take_turn` call in `run_round`, `step` went straight into `Monster::take_turn` with the same `this` address as `roster[0]`.

**Conclusion:** Polymorphism works the way I designed it. The array only knows it has `Combatant*` pointers, but each object knows its real type through its vtable, so `run_round` calls `take_turn` and C++ picks the Hero or Monster version without any type checks in my code.

## Session 2: Watching Ezren's HP during round 1

**Goal:** Verify that `take_damage` lowers HP by the right amount on each hit, and see what happens when a hit does more damage than the HP left.

I typed `run` and picked option 2 at the menu, so round 1 ran with the watchpoint set on Ezren's `current_hp`.

**Commands and output:**

```
Reading symbols from ./build/otari_roster...
(gdb) break run_round
Breakpoint 1 at 0x5268: file /home/inshuti-landry/OtariRoster/src/roster.cpp, line 32.
(gdb) run
Starting program: /home/inshuti-landry/OtariRoster/build/otari_roster

This GDB supports auto-downloading debuginfo from the following URLs:
  <https://debuginfod.ubuntu.com>
Enable debuginfod for this session? (y or [n]) y
Debuginfod has been enabled.
To make this setting permanent, add 'set debuginfod enabled on' to .gdbinit.
[Thread debugging using libthread_db enabled]
Using host libthread_db library "/lib/aarch64-linux-gnu/libthread_db.so.1".

1. Print roster (in initiative order)
2. Run one combat round
3. Find a combatant by name
4. Quit
Choice: 2

--- Round 1 ---

Breakpoint 1, run_round (roster=0xffffffffefd8, count=8)
    at /home/inshuti-landry/OtariRoster/src/roster.cpp:32
32          for (int i = 0; i < count; i++) {
(gdb) print roster[1]->name
$1 = "Ezren"
(gdb) watch -l roster[1]->current_hp
Hardware watchpoint 2: -location roster[1]->current_hp
(gdb) continue
Continuing.

Hardware watchpoint 2: -location roster[1]->current_hp

Old value = 16
New value = 12
Combatant::take_damage (this=0xaaaaaaad3390, amount=4)
    at /home/inshuti-landry/OtariRoster/src/combatant.cpp:22
22          if (current_hp < 0) {
(gdb) continue
Continuing.
Skeleton Guard 4 attacks Ezren: rolled 17 + 6 = 23 vs AC 15: HIT for 4 damage (Ezren HP: 12)
Ezren attacks Skeleton Guard 4: rolled 2 + 5 = 7 vs AC 16: MISS
Merisiel attacks Skeleton Guard 4: rolled 1 + 7 = 8 vs AC 16: MISS
Kyra attacks Skeleton Guard 4: rolled 20 + 4 = 24 vs AC 16: HIT for 4 damage (Skeleton Guard 4 HP: 0)

Hardware watchpoint 2: -location roster[1]->current_hp

Old value = 12
New value = 8
Combatant::take_damage (this=0xaaaaaaad3390, amount=4)
    at /home/inshuti-landry/OtariRoster/src/combatant.cpp:22
22          if (current_hp < 0) {
(gdb) backtrace
#0  Combatant::take_damage (this=0xaaaaaaad3390, amount=4)
    at /home/inshuti-landry/OtariRoster/src/combatant.cpp:22
#1  0x0000aaaaaaaa4100 in Combatant::attack (this=0xaaaaaaad3400,
    target=0xaaaaaaad3390) at /home/inshuti-landry/OtariRoster/src/combatant.cpp:42
#2  0x0000aaaaaaaa4e1c in Monster::take_turn (this=0xaaaaaaad3400,
    roster=0xffffffffefd8, count=8)
    at /home/inshuti-landry/OtariRoster/src/monster.cpp:14
#3  0x0000aaaaaaaa52d8 in run_round (roster=0xffffffffefd8, count=8)
    at /home/inshuti-landry/OtariRoster/src/roster.cpp:34
#4  0x0000aaaaaaaa2864 in main () at /home/inshuti-landry/OtariRoster/app/main.cpp:56
(gdb) continue
Continuing.
Skeleton Guard 1 attacks Ezren: rolled 18 + 6 = 24 vs AC 15: HIT for 4 damage (Ezren HP: 8)

Hardware watchpoint 2: -location roster[1]->current_hp

Old value = 8
New value = 4
Combatant::take_damage (this=0xaaaaaaad3390, amount=4)
    at /home/inshuti-landry/OtariRoster/src/combatant.cpp:22
22          if (current_hp < 0) {
(gdb) continue
Continuing.
Skeleton Guard 3 attacks Ezren: rolled 16 + 6 = 22 vs AC 15: HIT for 4 damage (Ezren HP: 4)
Skeleton Guard 2 attacks Ezren: rolled 3 + 6 = 9 vs AC 15: MISS

Hardware watchpoint 2: -location roster[1]->current_hp

Old value = 4
New value = -2
Combatant::take_damage (this=0xaaaaaaad3390, amount=6)
    at /home/inshuti-landry/OtariRoster/src/combatant.cpp:22
22          if (current_hp < 0) {
(gdb) print current_hp
$2 = -2
(gdb) quit
A debugging session is active.

        Inferior 1 [process 1016537] will be killed.

Quit anyway? (y or n) y
```

**What the debugger showed:** The watchpoint stopped four times while the monsters attacked Ezren in round 1: 16 to 12, 12 to 8, and 8 to 4 (three skeleton hits for 4 each), then 4 to -2 when the Zombie Shambler hit for 6. Every stop was inside `take_damage` on line 22, `if (current_hp < 0)`, right after the subtraction. `print current_hp` at the last stop showed -2. The `this` address in every stop was `0xaaaaaaad3390`, the same address Session 1 showed for `roster[1]` (Ezren). The backtrace showed the full call chain: `main` → `run_round` → `Monster::take_turn` → `attack` → `take_damage`.

**Conclusion:** Each hit lowered HP by exactly the attacker's damage, so the subtraction works. The -2 shows HP really does go negative for a moment when a hit is bigger than what's left, which is exactly why `take_damage` has the `if` that sets it back to 0. When I run the program normally, that same attack prints `(Ezren HP: 0)`, so the clamp fixes it before the function returns. The backtrace also confirms that monsters reach `take_damage` through `attack`, like my flowcharts show.