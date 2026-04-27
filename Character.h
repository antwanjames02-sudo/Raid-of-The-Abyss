#ifndef CHARACTER_H
#define CHARACTER_H

#include <string>

class Character {
protected:
    std::string name;
    int health;
    int maxHealth;
    int attackPower;
    int energy;
    int maxEnergy;
    int potions;
    bool defending;
    bool attackBoostReady;
    bool stunned;

public:
    Character(std::string name, int hp, int atk);
    virtual ~Character() {}

    virtual void basicAttack(Character& target) = 0;
    virtual void specialMove(Character& target) = 0;
    virtual std::string getClassName() const = 0;

    void takeDamage(int amount);
    void heal(int amount);
    void defend();

    bool isAlive() const;

    int getHealth() const;
    int getMaxHealth() const;
    int getEnergy() const;
    int getMaxEnergy() const;
    int getPotions() const;

    std::string getName() const;

    bool consumeEnergy(int amount);
    void addEnergy(int amount);

    bool usePotion();

    void resetDefend();

    void restoreFull();
    void giveAttackBoost();
    int applyAttackBoost(int baseDamage);

    void setStunned(bool value);
    bool isStunned() const;
};

#endif