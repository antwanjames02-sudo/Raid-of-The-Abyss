#ifndef HEALER_H
#define HEALER_H

#include "Character.h"

class Healer : public Character {
public:
    Healer(std::string name);

    void basicAttack(Character& target) override;
    void specialMove(Character& target) override;
    std::string getClassName() const override;
};

#endif