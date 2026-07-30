#include <iostream>
#include <string>
#include <vector>
#include <stdlib.h>  // <--- Changed from <cstdlib>
#include <time.h>    // <--- Changed from <ctime>

using namespace std;

// AGGREGATION RELATIONSHIP
// Weapon exists independently of the Hero.
class Weapon {
private:
    string name;
    int bonusDamage;
public:
    Weapon(string n, int dmg) : name(n), bonusDamage(dmg) {}
    string getName() const { return name; }
    int getBonusDamage() const { return bonusDamage; }
};

// OOP PILLARS: Abstraction & Encapsulation
class Character {
private:
    string name;
    int health;
    int maxHealth;

public:
    Character(string n, int hp) : name(n), health(hp), maxHealth(hp) {}
    virtual ~Character() {}

    string getName() const { return name; }
    int getHealth() const { return health; }
    bool isAlive() const { return health > 0; }

    void takeDamage(int dmg) {
        health -= dmg;
        if (health < 0) health = 0;
        cout << name << " took " << dmg << " damage! (HP: " << health << "/" << maxHealth << ")\n";
    }

    void heal(int amount) {
        health += amount;
        if (health > maxHealth) health = maxHealth;
        cout << name << " healed " << amount << " HP! (HP: " << health << "/" << maxHealth << ")\n";
    }

    virtual void attack(Character& target) = 0; 
};

// OOP PILLARS: Inheritance & Polymorphism
class Warrior : public Character {
private:
    Weapon* equippedWeapon;

public:
    Warrior(string n) : Character(n, 120), equippedWeapon(nullptr) {}

    void equipWeapon(Weapon* w) {
        equippedWeapon = w;
        cout << getName() << " equipped " << w->getName() << " (+" << w->getBonusDamage() << " ATK)!\n";
    }

    void attack(Character& target) override {
        int baseDmg = 15 + (rand() % 10);
        if (equippedWeapon != nullptr) {
            baseDmg += equippedWeapon->getBonusDamage();
        }
        cout << "\n " << getName() << " slashes fiercely!\n";
        target.takeDamage(baseDmg);
    }
};

class Mage : public Character {
private:
    int mana;

    // RECURSION: Recursive Chain Lightning
    void castChainLightning(Character& target, int dmg, int bounceCount) {
        if (bounceCount <= 0 || !target.isAlive()) return;

        cout << " Magic lightning bounces! (Bounce " << 4 - bounceCount << ")\n";
        target.takeDamage(dmg);

        castChainLightning(target, dmg * 0.7, bounceCount - 1);
    }

public:
    Mage(string n) : Character(n, 80), mana(100) {}

    void attack(Character& target) override {
        if (mana >= 30) {
            mana -= 30;
            cout << "\n " << getName() << " casts Recursive Chain Lightning! (Mana left: " << mana << ")\n";
            castChainLightning(target, 25, 3);
        } else {
            cout << "\n🪄 " << getName() << " casts Arcane Bolt!\n";
            target.takeDamage(10);
        }
    }
};

class GoblinBoss : public Character {
public:
    GoblinBoss() : Character("Goblin Warlord", 90) {}

    void attack(Character& target) override {
        int dmg = 10 + (rand() % 12);
        cout << "\n Goblin Warlord swings his spiked club!\n";
        target.takeDamage(dmg);
    }
};

// COMPOSITION RELATIONSHIP
// Rooms are owned inside Dungeon vector
class Room {
private:
    string description;
    bool hasEnemy;

public:
    Room(string desc, bool enemy) : description(desc), hasEnemy(enemy) {}
    string getDescription() const { return description; }
    bool containsEnemy() const { return hasEnemy; }
    void clearEnemy() { hasEnemy = false; }
};

class Dungeon {
private:
    vector<Room> rooms;

public:
    Dungeon() {
        rooms.push_back(Room("Dark Entrance Hall", false));
        rooms.push_back(Room("Goblin Guard Post", true));
        rooms.push_back(Room("Ancient Treasure Vault", true));
    }

    int getRoomCount() const { return rooms.size(); }
    Room& getRoom(int index) { return rooms[index]; }
};

// MAIN GAME LOOP
int main() {
    srand(time(0));

    cout << "   C++ OOP DUNGEON CRAWLER ENGINE      \n";

    Weapon legendarySword("Excalibur", 15);

    Character* hero = nullptr;
    int classChoice = 0;

    cout << "Choose your Hero Class:\n";
    cout << "1. Warrior (High HP, Melee Power)\n";
    cout << "2. Mage (Chain Lightning Recursion Spell)\n";
    cout << "Choice (1-2): ";
    cin >> classChoice;

    if (classChoice == 1) {
        Warrior* warrior = new Warrior("Thorin");
        warrior->equipWeapon(&legendarySword);
        hero = warrior;
    } else {
        hero = new Mage("Gandalf");
    }

    Dungeon dungeon;

    for (int i = 0; i < dungeon.getRoomCount(); i++) {
        Room& currentRoom = dungeon.getRoom(i);
        cout << "Entering Room " << (i + 1) << ": " << currentRoom.getDescription() << "\n";

        if (currentRoom.containsEnemy()) {
            GoblinBoss enemy;
            cout << " A wild " << enemy.getName() << " appeared!\n";

            while (hero->isAlive() && enemy.isAlive()) {
                cout << "\n[Your Turn] Choose Action:\n1. Attack\n2. Heal\nChoice: ";
                int action = 0;
                cin >> action;

                if (action == 1) {
                    hero->attack(enemy);
                } else if (action == 2) {
                    hero->heal(20);
                } else {
                    cout << "Invalid action! You lost your turn.\n";
                }

                if (enemy.isAlive()) {
                    enemy.attack(*hero);
                }
            }

            if (!hero->isAlive()) {
                cout << "\n You were defeated in room " << (i + 1) << "! Game Over.\n";
                delete hero;
                return 0;
            } else {
                cout << "\n You defeated the " << enemy.getName() << "!\n";
                currentRoom.clearEnemy();
            }
        } else {
            cout << "The room is quiet. You find a safe spot to rest.\n";
            hero->heal(15);
        }
    }

    cout << " CONGRATULATIONS! You cleared the Dungeon!\n";

    delete hero;
    return 0;
}