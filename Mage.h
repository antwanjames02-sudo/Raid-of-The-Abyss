#ifndef MAGE_H
#define MAGE_H

#include "Character.h"

class Mage : public Character {
public:
    Mage(std::string name);

    void basicAttack(Character& target) override;
    void specialMove(Character& target) override;
    std::string getClassName() const override;
};

#endif