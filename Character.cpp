#include "Character.h"
#include <iostream>

Character::Character(std::string name, int hp, int atk)
    : name(name),
      health(hp),
      maxHealth(hp),
      attackPower(atk),
      energy(100),
      maxEnergy(100),
      potions(3),
      defending(false),
      attackBoostReady(false),
      stunned(false) {}

void Character::takeDamage(int amount) {
    if (defending) {
        amount /= 2;
    }

    health -= amount;

    if (health < 0) {
        health = 0;
    }

    std::cout << name << " takes " << amount << " damage!\n";
}

void Character::heal(int amount) {
    health += amount;

    if (health > maxHealth) {
        health = maxHealth;
    }

    std::cout << name << " heals for " << amount << " HP!\n";
}

void Character::defend() {
    defending = true;
    std::cout << name << " is defending!\n";
}

bool Character::isAlive() const {
    return health > 0;
}

int Character::getHealth() const {
    return health;
}

int Character::getMaxHealth() const {
    return maxHealth;
}

int Character::getEnergy() const {
    return energy;
}

int Character::getMaxEnergy() const {
    return maxEnergy;
}

int Character::getPotions() const {
    return potions;
}

std::string Character::getName() const {
    return name;
}

bool Character::consumeEnergy(int amount) {
    if (energy < amount) {
        std::cout << name << " does not have enough energy!\n";
        return false;
    }

    energy -= amount;
    return true;
}

void Character::addEnergy(int amount) {
    energy += amount;

    if (energy > maxEnergy) {
        energy = maxEnergy;
    }
}

bool Character::usePotion() {
    if (potions <= 0) {
        std::cout << name << " has no potions left!\n";
        return false;
    }

    if (health >= maxHealth) {
        std::cout << name << " is already at full health!\n";
        return false;
    }

    potions--;
    std::cout << name << " uses a potion!\n";
    heal(40);

    return true;
}

void Character::resetDefend() {
    defending = false;
}

void Character::restoreFull() {
    health = maxHealth;
    energy = maxEnergy;
    stunned = false;

    std::cout << name << " has been restored to full HP and Energy!\n";
}

void Character::giveAttackBoost() {
    attackBoostReady = true;
}

int Character::applyAttackBoost(int baseDamage) {
    if (attackBoostReady) {
        attackBoostReady = false;
        std::cout << name << "'s attack is empowered by War Cry!\n";
        return baseDamage * 3 / 2;
    }

    return baseDamage;
}

void Character::setStunned(bool value) {
    stunned = value;
}

bool Character::isStunned() const {
    return stunned;
}