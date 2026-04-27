#include "Boss.h"
#include <iostream>

Boss::Boss()
    : Character("Abyss King", 2000, 35),
      rage(0),
      maxRage(100) {}

void Boss::basicAttack(Character& target) {
    std::cout << "Abyss King slashes at " << target.getName() << "!\n";
    target.takeDamage(attackPower);
    addRage(20);
}

void Boss::specialMove(Character& target) {
    if (rage >= 100) {
        std::cout << "Abyss King unleashes RAGE SMASH on "
                  << target.getName() << "!\n";

        target.takeDamage(attackPower * 4);
        rage = 0;
    }
    else {
        basicAttack(target);
    }
}

std::string Boss::getClassName() const {
    return "Boss";
}

int Boss::getRage() const {
    return rage;
}

int Boss::getMaxRage() const {
    return maxRage;
}

void Boss::addRage(int amount) {
    rage += amount;

    if (rage > maxRage) {
        rage = maxRage;
    }
}

void Boss::reduceRage(int amount) {
    rage -= amount;

    if (rage < 0) {
        rage = 0;
    }
}