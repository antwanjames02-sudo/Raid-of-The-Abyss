#ifndef PLAYER_H
#define PLAYER_H

#include "Character.h"

class Player : public Character {
protected:
    int potions; // [cite: 84]

public:
    Player(std::string n, int hp, int atk, int pots) 
        : Character(n, hp, atk), potions(pots) {}

    void usePotion() { // [cite: 86]
        if (potions > 0) {
            heal(30);
            potions--;
            std::cout << name << " used a potion! Potions left: " << potions << "\n";
        } else {
            std::cout << "No potions left!\n";
        }
    }
};

class Warrior : public Player {
public:
    Warrior() : Player("Warrior", 150, 20, 2) {}
    int basicAttack(Character& target) override { return target.takeDamage(attackPower), attackPower; }
    int specialMove(Character& target) override { return target.takeDamage(attackPower * 2), attackPower * 2; }
    std::string getClassName() override { return "Warrior"; }
};

class Mage : public Player {
public:
    Mage() : Player("Mage", 100, 30, 1) {}
    int basicAttack(Character& target) override { return target.takeDamage(attackPower), attackPower; }
    int specialMove(Character& target) override { return target.takeDamage(attackPower * 3), attackPower * 3; }
    std::string getClassName() override { return "Mage"; }
};

class Healer : public Player {
public:
    Healer() : Player("Healer", 120, 10, 3) {}
    int basicAttack(Character& target) override { return target.takeDamage(attackPower), attackPower; }
    int specialMove(Character& target) override { heal(40); return 0; } // Healer heals self for special
    std::string getClassName() override { return "Healer"; }
};

#endif