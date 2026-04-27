#ifndef GAME_H
#define GAME_H

#include <vector>
#include "Character.h"
#include "Boss.h"

class Game {
private:
    std::vector<Character*> heroes;
    Boss boss;

public:
    Game();
    ~Game();

    void run();
};

#endif