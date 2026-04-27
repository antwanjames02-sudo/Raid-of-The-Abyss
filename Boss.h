#ifndef BOSS_H
#define BOSS_H

#include "Character.h"
#include <string>

class Boss : public Character {
private:
    int rage;
    int maxRage;

public:
    Boss();

    void basicAttack(Character& target) override;
    void specialMove(Character& target) override;
    std::string getClassName() const override;

    int getRage() const;
    int getMaxRage() const;
    void addRage(int amount);
    void reduceRage(int amount);
};

#endif