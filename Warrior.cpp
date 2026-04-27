#include "Warrior.h"
#include <iostream>

Warrior::Warrior(std::string name)
    : Character(name, 150, 25) {}

void Warrior::basicAttack(Character& target) {
    std::cout << name << " swings a heavy blade!\n";
    target.takeDamage(attackPower);
}

void Warrior::specialMove(Character& target) {
    const int cost = 30;

    if (!consumeEnergy(cost)) {
        return;
    }

    std::cout << name << " uses Power Strike!\n";
    target.takeDamage(attackPower * 2);
}

std::string Warrior::getClassName() const {
    return "Warrior";
}