#ifndef WARRIOR_H
#define WARRIOR_H

#include "Character.h"

class Warrior : public Character {
public:
    Warrior(std::string name);

    void basicAttack(Character& target) override;
    void specialMove(Character& target) override;
    std::string getClassName() const override;
};

#endif