#include "Game.h"
#include "Warrior.h"
#include "Mage.h"
#include "Healer.h"
#include <iostream>
#include <cstdlib>
#include <string>
#include <ctime>

Game::Game() {
    srand(static_cast<unsigned int>(time(0)));

    heroes.push_back(new Warrior("Thor"));
    heroes.push_back(new Mage("Merlin"));
    heroes.push_back(new Healer("Aeris"));
}

Game::~Game() {
    for (auto hero : heroes) {
        delete hero;
    }
}

void clearScreen() {
    system("cls");
}

void pauseGame() {
    std::cout << "\nPress ENTER to continue...";
    std::cin.ignore();
    std::cin.get();
}

void printBar(std::string label, int current, int max) {
    const int barLength = 20;
    int filled = (current * barLength) / max;

    std::cout << label << " [";

    for (int i = 0; i < barLength; i++) {
        if (i < filled) {
            std::cout << "#";
        }
        else {
            std::cout << "-";
        }
    }

    std::cout << "] " << current << "/" << max << "\n";
}

bool chance(int percent) {
    return (rand() % 100) < percent;
}

Character* getRandomLivingHero(std::vector<Character*>& heroes) {
    std::vector<Character*> livingHeroes;

    for (auto hero : heroes) {
        if (hero->isAlive()) {
            livingHeroes.push_back(hero);
        }
    }

    if (livingHeroes.empty()) {
        return NULL;
    }

    int index = rand() % livingHeroes.size();
    return livingHeroes[index];
}

void tryApplyBleed(Character* hero, int& bleedTurns, int& bleedGuaranteedTurns) {
    if (hero->getClassName() == "Warrior" && chance(20)) {
        bleedTurns = 5;
        bleedGuaranteedTurns = 2;

        std::cout << "\nThe Warrior's strike tears open the Abyss King!\n";
        std::cout << "The Abyss King has been afflicted with BLEED!\n";
    }
}

void tryApplyBurn(Character* hero, int& burnTurns, int& burnGuaranteedTurns) {
    if (hero->getClassName() == "Mage" && chance(50)) {
        burnTurns = 3;
        burnGuaranteedTurns = 1;

        std::cout << "\nThe meteor flames cling to the Abyss King!\n";
        std::cout << "The Abyss King has been afflicted with BURN!\n";
    }
}

void tryMageSiphon(Character* hero, Boss& boss) {
    if (hero->getClassName() == "Mage" && chance(50)) {
        int stolen = 10;

        boss.reduceRage(stolen);
        hero->addEnergy(stolen);

        std::cout << "\nThe Mage has siphoned the Abyss King's Primal Energy!\n";
        std::cout << "The Mage steals 10 Rage and converts it into Energy!\n";
    }
}

void applyHealerLeech(Character* hero) {
    if (hero->getClassName() == "Healer") {
        int healAmount = hero->getMaxHealth() / 100;

        if (healAmount < 1) {
            healAmount = 1;
        }

        std::cout << "\nThe healer regained " << healAmount << " HP!\n";
        hero->heal(healAmount);
    }
}

void applyBossStatusEffects(Boss& boss,
                            int& bleedTurns,
                            int& bleedGuaranteedTurns,
                            int& burnTurns,
                            int& burnGuaranteedTurns) {
    if (bleedTurns > 0) {
        int bleedDamage = boss.getMaxHealth() / 10;

        std::cout << "\nThe Abyss King is Bleeding, "
                  << bleedDamage << " health has been lost!\n";

        boss.takeDamage(bleedDamage);
        bleedTurns--;

        if (bleedGuaranteedTurns > 0) {
            bleedGuaranteedTurns--;
        }
        else if (bleedTurns > 0 && chance(40)) {
            bleedTurns = 0;
            std::cout << "The bleeding has ceased!\n";
        }

        if (bleedTurns == 0) {
            std::cout << "The bleeding has ceased!\n";
        }
    }

    if (burnTurns > 0) {
        int burnDamage = 100;

        std::cout << "\nThe Abyss King is Burning, "
                  << burnDamage << " health has been lost!\n";

        boss.takeDamage(burnDamage);
        burnTurns--;

        if (burnGuaranteedTurns > 0) {
            burnGuaranteedTurns--;
        }
        else if (burnTurns > 0 && chance(40)) {
            burnTurns = 0;
            std::cout << "The Burning has ceased!\n";
        }

        if (burnTurns == 0) {
            std::cout << "The Burning has ceased!\n";
        }
    }
}

bool performAttackMenu(Character* hero, Boss& boss,
                       int& bleedTurns, int& bleedGuaranteedTurns) {
    int choice;

    std::cout << "\nChoose an attack:\n";
    std::cout << "0. Go Back\n";

    if (hero->getClassName() == "Warrior") {
        std::cout << "1. Blade Slash      | Energy: 0  | Damage: 30  | 20% chance to Bleed\n";
        std::cout << "2. Cleaving Strike  | Energy: 20 | Damage: 55  | 20% chance to Bleed\n";
        std::cout << "3. Shield Breaker   | Energy: 35 | Damage: 80  | 20% chance to Bleed\n";
        std::cout << "Choice: ";

        std::cin >> choice;

        if (choice == 0) return false;

        if (choice == 1) {
            std::cout << hero->getName() << " uses Blade Slash!\n";
            boss.takeDamage(hero->applyAttackBoost(30));
            tryApplyBleed(hero, bleedTurns, bleedGuaranteedTurns);
            return true;
        }
        else if (choice == 2) {
            if (!hero->consumeEnergy(20)) return false;

            std::cout << hero->getName() << " uses Cleaving Strike!\n";
            boss.takeDamage(hero->applyAttackBoost(55));
            tryApplyBleed(hero, bleedTurns, bleedGuaranteedTurns);
            return true;
        }
        else if (choice == 3) {
            if (!hero->consumeEnergy(35)) return false;

            std::cout << hero->getName() << " uses Shield Breaker!\n";
            boss.takeDamage(hero->applyAttackBoost(80));
            tryApplyBleed(hero, bleedTurns, bleedGuaranteedTurns);
            return true;
        }
    }
    else if (hero->getClassName() == "Mage") {
        std::cout << "1. Arcane Bolt      | Energy: 0  | Damage: 25  | 50% chance to Siphon Rage\n";
        std::cout << "2. Ice Lance        | Energy: 25 | Damage: 70  | Piercing ice attack\n";
        std::cout << "3. Meteor Spark     | Energy: 45 | Damage: 110 | Explosive magic burst\n";
        std::cout << "Choice: ";

        std::cin >> choice;

        if (choice == 0) return false;

        if (choice == 1) {
            std::cout << hero->getName() << " casts Arcane Bolt!\n";
            boss.takeDamage(hero->applyAttackBoost(25));
            tryMageSiphon(hero, boss);
            return true;
        }
        else if (choice == 2) {
            if (!hero->consumeEnergy(25)) return false;

            std::cout << hero->getName() << " casts Ice Lance!\n";
            boss.takeDamage(hero->applyAttackBoost(70));
            return true;
        }
        else if (choice == 3) {
            if (!hero->consumeEnergy(45)) return false;

            std::cout << hero->getName() << " casts Meteor Spark!\n";
            boss.takeDamage(hero->applyAttackBoost(110));
            return true;
        }
    }
    else if (hero->getClassName() == "Healer") {
        std::cout << "1. Staff Strike     | Energy: 0  | Damage: 18  | Leech 1% max HP\n";
        std::cout << "2. Radiant Smite    | Energy: 20 | Damage: 45  | Light-based attack\n";
        std::cout << "3. Holy Burst       | Energy: 35 | Damage: 65  | Strong holy blast\n";
        std::cout << "Choice: ";

        std::cin >> choice;

        if (choice == 0) return false;

        if (choice == 1) {
            std::cout << hero->getName() << " uses Staff Strike!\n";
            boss.takeDamage(hero->applyAttackBoost(18));
            applyHealerLeech(hero);
            return true;
        }
        else if (choice == 2) {
            if (!hero->consumeEnergy(20)) return false;

            std::cout << hero->getName() << " uses Radiant Smite!\n";
            boss.takeDamage(hero->applyAttackBoost(45));
            return true;
        }
        else if (choice == 3) {
            if (!hero->consumeEnergy(35)) return false;

            std::cout << hero->getName() << " uses Holy Burst!\n";
            boss.takeDamage(hero->applyAttackBoost(65));
            return true;
        }
    }

    std::cout << "Invalid attack choice.\n";
    return false;
}

bool performSpecialMenu(Character* hero, Boss& boss, std::vector<Character*>& heroes,
                        int& bossStunTurns, int& healthBoostTurns,
                        int& bleedTurns, int& bleedGuaranteedTurns,
                        int& burnTurns, int& burnGuaranteedTurns) {
    int choice;

    std::cout << "\nChoose a special move:\n";
    std::cout << "0. Go Back\n";

    if (hero->getClassName() == "Warrior") {
        std::cout << "1. Heavy Bludgeon | Energy: 60 | Damage: 50 | Stuns boss and pauses rage\n";
        std::cout << "2. War Cry        | Energy: 60 | Buffs party's next offensive move by 1.5x\n";
        std::cout << "Choice: ";

        std::cin >> choice;

        if (choice == 0) return false;

        if (choice == 1) {
            if (!hero->consumeEnergy(60)) return false;

            std::cout << "\n" << hero->getName()
                      << " crushes the ground with HEAVY BLUDGEON!\n";
            std::cout << "The Abyss King is stunned and its rage meter freezes!\n";

            boss.takeDamage(hero->applyAttackBoost(50));
            tryApplyBleed(hero, bleedTurns, bleedGuaranteedTurns);

            bossStunTurns = 1;
            return true;
        }
        else if (choice == 2) {
            if (!hero->consumeEnergy(60)) return false;

            std::cout << "\n" << hero->getName()
                      << " releases a thunderous WAR CRY!\n";
            std::cout << "The party's next offensive moves are empowered!\n";

            for (auto member : heroes) {
                if (member->isAlive()) {
                    member->giveAttackBoost();
                }
            }

            return true;
        }
    }
    else if (hero->getClassName() == "Mage") {
        std::cout << "1. Meteor Storm | Energy: 90 | Damage: 90 x3 | 50% chance to Burn\n";
        std::cout << "2. Replenish    | Energy: 30 | Restores 30 Energy to Warrior and Healer\n";
        std::cout << "Choice: ";

        std::cin >> choice;

        if (choice == 0) return false;

        if (choice == 1) {
            if (!hero->consumeEnergy(90)) return false;

            std::cout << "\nThe Mage calls upon a raging METEOR STORM!\n";

            int damage = hero->applyAttackBoost(90);

            for (int i = 1; i <= 3; i++) {
                std::cout << "Meteor " << i << " crashes into the Abyss King!\n";
                boss.takeDamage(damage);
            }

            tryApplyBurn(hero, burnTurns, burnGuaranteedTurns);
            return true;
        }
        else if (choice == 2) {
            if (!hero->consumeEnergy(30)) return false;

            std::cout << "\n" << hero->getName()
                      << " channels REPLENISH through the party!\n";

            for (auto member : heroes) {
                if (member->isAlive() && member->getClassName() != "Mage") {
                    member->addEnergy(30);
                    std::cout << member->getName()
                              << " restores 30 Energy!\n";
                }
            }

            return true;
        }
    }
    else if (hero->getClassName() == "Healer") {
        std::cout << "1. Revive       | Energy: 100 | Revives one defeated party member\n";
        std::cout << "2. Health Boost | Energy: 30  | Heals all living allies by 30 for 3 rounds\n";
        std::cout << "Choice: ";

        std::cin >> choice;

        if (choice == 0) return false;

        if (choice == 1) {
            if (!hero->consumeEnergy(100)) return false;

            std::vector<Character*> defeatedHeroes;

            for (auto member : heroes) {
                if (!member->isAlive()) {
                    defeatedHeroes.push_back(member);
                }
            }

            if (defeatedHeroes.empty()) {
                std::cout << "No party members are defeated. Revive cannot be used.\n";
                hero->addEnergy(100);
                return false;
            }

            std::cout << "\nChoose a party member to revive:\n";
            std::cout << "0. Go Back\n";

            for (int i = 0; i < defeatedHeroes.size(); i++) {
                std::cout << i + 1 << ". "
                          << defeatedHeroes[i]->getName()
                          << " the " << defeatedHeroes[i]->getClassName()
                          << "\n";
            }

            std::cout << "Choice: ";

            int reviveChoice;
            std::cin >> reviveChoice;

            if (reviveChoice == 0) {
                hero->addEnergy(100);
                return false;
            }

            if (reviveChoice < 1 || reviveChoice > defeatedHeroes.size()) {
                std::cout << "Invalid revive choice.\n";
                hero->addEnergy(100);
                return false;
            }

            Character* revived = defeatedHeroes[reviveChoice - 1];

            std::cout << "\nThe Healer calls a soul back from the abyss!\n";
            std::cout << "The Healer has revived "
                      << revived->getName()
                      << " the " << revived->getClassName()
                      << "!\n";

            revived->restoreFull();
            return true;
        }
        else if (choice == 2) {
            if (healthBoostTurns > 0) {
                std::cout << "Health Boost is already active!\n";
                return false;
            }

            if (!hero->consumeEnergy(30)) return false;

            std::cout << "\n" << hero->getName()
                      << " invokes HEALTH BOOST!\n";
            std::cout << "A healing aura surrounds the party for 3 rounds!\n";

            healthBoostTurns = 3;
            return true;
        }
    }

    std::cout << "Invalid special choice.\n";
    return false;
}

void applyHealthBoost(std::vector<Character*>& heroes, int& healthBoostTurns) {
    if (healthBoostTurns <= 0) {
        return;
    }

    std::cout << "\nHealth Boost restores the party!\n";

    for (auto hero : heroes) {
        if (hero->isAlive()) {
            hero->heal(30);
        }
    }

    healthBoostTurns--;
}

void Game::run() {
    int bossStunTurns = 0;
    int healthBoostTurns = 0;

    int bleedTurns = 0;
    int bleedGuaranteedTurns = 0;

    int burnTurns = 0;
    int burnGuaranteedTurns = 0;

    while (true) {
        clearScreen();

        std::cout << "========================================\n";
        std::cout << "          RAID OF THE ABYSS KING        \n";
        std::cout << "========================================\n\n";

        applyHealthBoost(heroes, healthBoostTurns);

        std::cout << "--------------- HERO TEAM --------------\n";

        for (auto hero : heroes) {
            std::cout << "\n" << hero->getName()
                      << " the " << hero->getClassName();

            if (!hero->isAlive()) {
                std::cout << " [DEFEATED]";
            }

            if (hero->isStunned() && hero->isAlive()) {
                std::cout << " [STUNNED]";
            }

            std::cout << "\n";

            printBar("HP     ", hero->getHealth(), hero->getMaxHealth());
            printBar("Energy ", hero->getEnergy(), hero->getMaxEnergy());

            std::cout << "Potions: " << hero->getPotions() << "\n";
        }

        std::cout << "\n--------------- BOSS -------------------\n";
        std::cout << boss.getName() << "\n";
        printBar("HP     ", boss.getHealth(), boss.getMaxHealth());
        printBar("Rage   ", boss.getRage(), boss.getMaxRage());

        if (bleedTurns > 0) {
            std::cout << "Status: BLEED active\n";
        }

        if (burnTurns > 0) {
            std::cout << "Status: BURN active\n";
        }

        std::cout << "\n========================================\n";

        for (auto hero : heroes) {
            if (!hero->isAlive()) {
                continue;
            }

            if (hero->isStunned()) {
                std::cout << "\n" << hero->getName()
                          << " the " << hero->getClassName()
                          << " is stunned and loses this turn!\n";
                hero->setStunned(false);
                pauseGame();
                continue;
            }

            std::cout << "\n----------------------------------------\n";
            std::cout << "Current Turn: " << hero->getName()
                      << " the " << hero->getClassName() << "\n";
            std::cout << "----------------------------------------\n";

            printBar("HP     ", hero->getHealth(), hero->getMaxHealth());
            printBar("Energy ", hero->getEnergy(), hero->getMaxEnergy());
            std::cout << "Potions: " << hero->getPotions() << "\n";

            std::cout << "\nChoose an action:\n";
            std::cout << "1. Attack\n";
            std::cout << "2. Special\n";
            std::cout << "3. Defend\n";
            std::cout << "4. Use Potion\n";
            std::cout << "Choice: ";

            bool turnComplete = false;

            while (!turnComplete) {
                int choice;
                std::cin >> choice;

                switch (choice) {
                    case 1:
                        if (performAttackMenu(hero, boss,
                                              bleedTurns, bleedGuaranteedTurns)) {
                            turnComplete = true;
                        }
                        else {
                            std::cout << "Choose another action: ";
                        }
                        break;

                    case 2:
                        if (performSpecialMenu(hero, boss, heroes,
                                               bossStunTurns, healthBoostTurns,
                                               bleedTurns, bleedGuaranteedTurns,
                                               burnTurns, burnGuaranteedTurns)) {
                            turnComplete = true;
                        }
                        else {
                            std::cout << "Choose another action: ";
                        }
                        break;

                    case 3:
                        hero->defend();
                        hero->addEnergy(20);
                        std::cout << hero->getName() << " gains 20 Energy for defending!\n";
                        turnComplete = true;
                        break;

                    case 4:
                        if (hero->usePotion()) {
                            turnComplete = true;
                        }
                        else {
                            std::cout << "Choose another action: ";
                        }
                        break;

                    default:
                        std::cout << "Invalid choice. Try again: ";
                        break;
                }
            }

            hero->addEnergy(15);

            if (!boss.isAlive()) {
                std::cout << "\n========================================\n";
                std::cout << "VICTORY! You defeated the Abyss King!\n";
                std::cout << "========================================\n";
                return;
            }

            pauseGame();
        }

        clearScreen();

        std::cout << "========================================\n";
        std::cout << "              BOSS TURN                 \n";
        std::cout << "========================================\n\n";

        applyBossStatusEffects(boss,
                               bleedTurns, bleedGuaranteedTurns,
                               burnTurns, burnGuaranteedTurns);

        if (!boss.isAlive()) {
            std::cout << "\n========================================\n";
            std::cout << "VICTORY! The Abyss King fell to lingering wounds!\n";
            std::cout << "========================================\n";
            return;
        }

        if (bossStunTurns > 0) {
            std::cout << "\nThe Abyss King is stunned and cannot move!\n";
            std::cout << "Its rage meter remains frozen this turn.\n";
            bossStunTurns--;
        }
        else if (boss.getRage() >= 100) {
            Character* target = getRandomLivingHero(heroes);

            if (target != NULL) {
                boss.specialMove(*target);

                std::cout << "\nRUPTURE explodes through the party!\n";

                for (auto hero : heroes) {
                    if (hero->isAlive() && hero != target) {
                        hero->takeDamage(30);
                    }
                }
            }
        }
        else if (boss.getRage() >= 80) {
            std::cout << "The Abyss King prepares for a massive Attack...\n";
            boss.addRage(20);
        }
        else {
            for (int attackNumber = 1; attackNumber <= 2; attackNumber++) {
                Character* target = getRandomLivingHero(heroes);

                if (target != NULL) {
                    std::cout << "\nAbyss King attack " << attackNumber
                              << " targets " << target->getName()
                              << " the " << target->getClassName() << "!\n\n";

                    boss.basicAttack(*target);

                    if (target->isAlive() && chance(40)) {
                        target->setStunned(true);
                        std::cout << "\n" << target->getClassName()
                                  << " has been stunned!\n";
                    }
                }
            }
        }

        bool allDead = true;

        for (auto hero : heroes) {
            if (hero->isAlive()) {
                allDead = false;
                break;
            }
        }

        if (allDead) {
            std::cout << "\n========================================\n";
            std::cout << "DEFEAT... All heroes have fallen.\n";
            std::cout << "The Abyss King is victorious.\n";
            std::cout << "========================================\n";
            return;
        }

        for (auto hero : heroes) {
            hero->resetDefend();
        }

        pauseGame();
    }
}