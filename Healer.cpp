#include "Healer.h"
#include <iostream>

Healer::Healer(std::string name)
    : Character(name, 120, 15) {}

void Healer::basicAttack(Character& target) {
    std::cout << name << " bonks the enemy with a staff!\n";
    target.takeDamage(attackPower);
}

void Healer::specialMove(Character& target) {
    const int cost = 35;

    if (!consumeEnergy(cost)) {
        return;
    }

    std::cout << name << " casts Heal!\n";
    heal(30);
}

std::string Healer::getClassName() const {
    return "Healer";
}