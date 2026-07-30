# Dungeon Crawler Engine

A terminal-based, turn-based RPG engine built in **pure C++** to demonstrate fundamental Object-Oriented Programming (OOP) principles, object relationships, and recursive algorithm design.

---

# Technologies & Tools Used

| Component | Details |
|-----------|---------|
| **Language** | C++ (C++17 Standard) |
| **Compiler** | MinGW-w64 GCC (`g++`) with static linking (`-static`) |
| **Development Environment** | Visual Studio Code |
| **Standard Libraries** | `<iostream>`, `<string>`, `<vector>`, `<cstdlib>`, `<ctime>` |
| **Terminal** | Windows PowerShell |

---

# Core Concepts Implemented

## 1. The Four Pillars of Object-Oriented Programming

### Encapsulation

Character attributes such as `health`, `maxHealth`, and `mana` are declared as `private`, preventing direct external modification. These values are accessed and modified safely through getter functions and controlled methods such as:

- `takeDamage()`
- `heal()`

This ensures data integrity throughout gameplay.

---

### Abstraction

The project uses an abstract base class named `Character`, which defines the common interface shared by all playable characters and enemies.

```cpp
virtual void attack(Character& target) = 0;
```

This pure virtual function hides the internal attack implementation while forcing every derived class to implement its own combat behavior.

---

### Inheritance

The following classes inherit common properties and functionality from the base `Character` class:

- Warrior
- Mage
- GoblinBoss

This avoids code duplication while allowing specialized behavior.

---

### Polymorphism

Runtime polymorphism is achieved through method overriding.

Example:

```cpp
hero->attack(enemy);
```

Depending on the actual object stored inside `hero`, C++ automatically invokes:

- Warrior's melee attack
- Mage's recursive spell attack

without requiring any changes to the calling code.

---

# Object Relationships

## Aggregation

The project demonstrates aggregation using the `Weapon` class.

A `Warrior` stores a pointer to an external weapon:

```cpp
Weapon* weapon;
```

Since the weapon exists independently of the warrior, this represents a **has-a** relationship through aggregation.

---

## Composition

The `Dungeon` class owns a collection of rooms.

```cpp
std::vector<Room> rooms;
```

Since every `Room` object is created and destroyed along with the `Dungeon`, this represents composition.

---

# Algorithms and Control Logic

## Recursive Algorithm

The `Mage` class implements **Chain Lightning** using recursion.

The recursive function repeatedly bounces the spell while reducing damage by **30%** on every bounce.

Execution terminates when either:

- `bounceCount <= 0`
- the target has been defeated

This demonstrates recursive problem solving with a clearly defined base case.

---

## Control Flow

The game makes use of standard C++ control structures:

- `while` loops for turn-based combat
- `for` loops for dungeon progression
- `if/else` statements for combat decisions and health management

---

## Randomization

Combat damage is randomized using:

```cpp
rand()
```

The random number generator is initialized with:

```cpp
srand(time(0));
```

ensuring different attack values during every game session.

---

# Execution and Output Analysis

The project was successfully executed and verified using both playable hero classes.

---

## Test Case 1 — Warrior (Thorin)

### Initial Setup

- Hero Class: Warrior
- Initial Health: **120 HP**
- Equipped Weapon: **Excalibur (+15 Attack)**

This demonstrates the aggregation relationship between the `Warrior` and `Weapon` classes.

---

### Room 1 — Dark Entrance Hall

- Non-combat room
- Hero rests
- Health remains at **120/120**

---

### Room 2 — Goblin Guard Post

Enemy:

- Goblin Warlord
- 90 HP

Combat summary:

- Heavy melee attacks dealt approximately:
  - 30 damage
  - 38 damage
  - 32 damage
- Boss defeated quickly
- Warrior received only minor damage:
  - 12 HP
  - 10 HP

---

### Room 3 — Ancient Treasure Vault

Combat strategy:

- Warrior heals for **20 HP**
- Executes multiple heavy melee attacks:
  - 38 damage
  - 30 damage
  - 36 damage

Dungeon successfully completed.

---

## Test Case 2 — Mage (Gandalf)

### Initial Setup

- Hero Class: Mage
- Health: **80 HP**
- Mana: **100**

---

### Room 1 — Dark Entrance Hall

- Non-combat room
- Hero rests
- Returns to maximum health

---

### Room 2 — Goblin Guard Post

Mage casts **Recursive Chain Lightning**.

Spell properties:

- Mana Cost: **30**
- Three recursive bounces

Damage progression:

```
25 → 17 → 11
```

The spell reduces the Goblin Warlord's health from:

```
90 HP → 37 HP
```

within a single turn.

During the following turn, recursion automatically terminates once the enemy reaches zero health, demonstrating a proper recursive base case.

---

### Room 3 — Ancient Treasure Vault

The Mage expends almost all available mana.

Remaining mana:

```
10
```

Since Chain Lightning requires **30 mana**, the combat engine automatically switches to the fallback attack:

```
Arcane Bolt
```

Damage:

```
10 Attack
```

The Mage alternates between healing and basic attacks before ultimately defeating the boss and completing the dungeon.

---

# Build Instructions

## Step 1 — Compile

Open PowerShell and execute:

```powershell
& "C:\Program Files\CodeBlocks\MinGW\bin\g++.exe" -static main.cpp -o game.exe
```

---

## Step 2 — Enable UTF-8 Support (Optional)

```powershell
chcp 65001
```

---

## Step 3 — Run the Game

```powershell
.\game.exe
```

---

# Project Summary

This project demonstrates the practical implementation of core Object-Oriented Programming concepts in C++, including:

- Encapsulation
- Abstraction
- Inheritance
- Polymorphism
- Aggregation
- Composition
- Recursive algorithms
- Dynamic combat logic
- Randomized gameplay mechanics

The result is a modular, interactive terminal-based dungeon crawler that showcases clean object-oriented design, structured software architecture, runtime polymorphism, and recursive problem solving within a fully functional RPG engine.