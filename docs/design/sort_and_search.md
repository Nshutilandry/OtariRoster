# Sort and Search Flowcharts

## sort_by_initiative (insertion sort, highest first)

```mermaid
flowchart TD
    A([Start sort_by_initiative]) --> B["i = 1"]
    B --> C{"i < count?"}
    C -- No --> Y([End: roster sorted highest to lowest])
    C -- Yes --> D["key = roster[i]<br>j = i - 1"]
    D --> E{"j >= 0?"}
    E -- No --> H["roster[j + 1] = key<br>i = i + 1"]
    E -- Yes --> F{"roster[j] initiative < key initiative?<br>(strictly less, so ties stay in place)"}
    F -- Yes --> G["roster[j + 1] = roster[j]<br>j = j - 1"]
    G --> E
    F -- No --> H
    H --> C
```

### Trace: 4 combatants

Starting roster (initiative in parentheses). Merisiel and Ezren are tied on purpose to show stability.

`[Merisiel (12), Kyra (18), Ezren (12), Skeleton Guard 1 (20)]`

| Pass | key | Comparisons | What happens | Roster after the pass |
|---|---|---|---|---|
| i = 1 | Kyra (18) | Merisiel 12 < 18? Yes. j becomes -1, loop stops | Merisiel shifts right, Kyra goes to index 0 | Kyra (18), Merisiel (12), Ezren (12), Skeleton Guard 1 (20) |
| i = 2 | Ezren (12) | Merisiel 12 < 12? No | Nothing shifts, Ezren stays at index 2. Merisiel stays ahead of Ezren because the sort is stable | Kyra (18), Merisiel (12), Ezren (12), Skeleton Guard 1 (20) |
| i = 3 | Skeleton Guard 1 (20) | Ezren 12 < 20? Yes. Merisiel 12 < 20? Yes. Kyra 18 < 20? Yes. j becomes -1, loop stops | Ezren, Merisiel, and Kyra each shift right, Skeleton Guard 1 goes to index 0 | Skeleton Guard 1 (20), Kyra (18), Merisiel (12), Ezren (12) |

i = 4 is not less than count (4), so the sort ends. Total: 5 comparisons.

## find_by_name (linear search)

```mermaid
flowchart TD
    A([Start find_by_name]) --> B["i = 0"]
    B --> C{"i < count?"}
    C -- No --> N(["return -1: not found"])
    C -- Yes --> D{"roster[i]->get_name() == name?"}
    D -- Yes --> F(["return i"])
    D -- No --> E["i = i + 1"]
    E --> C
```

### Trace: 4 combatants

Sorted roster from the trace above: `[Skeleton Guard 1, Kyra, Merisiel, Ezren]`

**Searching for "Merisiel":**

| i | roster[i] | Match? |
|---|---|---|
| 0 | Skeleton Guard 1 | No |
| 1 | Kyra | No |
| 2 | Merisiel | Yes, return 2 |

3 comparisons.

**Searching for "Valeros" (not in the roster):**

| i | roster[i] | Match? |
|---|---|---|
| 0 | Skeleton Guard 1 | No |
| 1 | Kyra | No |
| 2 | Merisiel | No |
| 3 | Ezren | No |
| 4 | (i < count is false) | Return -1 |

4 comparisons. This is the worst case: n comparisons for n combatants.
