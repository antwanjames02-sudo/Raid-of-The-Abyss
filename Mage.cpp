#include "Mage.h"
#include <iostream>

Mage::Mage(std::string name)
    : Character(name, 100, 20) {}

void Mage::basicAttack(Character& target) {
    std::cout << name << " casts a magic bolt!\n";
    target.takeDamage(attackPower);
}

void Mage::specialMove(Character& target) {
    const int cost = 40;

    if (!consumeEnergy(cost)) {
        return;
    }

    std::cout << name << " casts Fireball!\n";
    target.takeDamage(attackPower * 3);
}

std::string Mage::getClassName() const {
    return "Mage";
}