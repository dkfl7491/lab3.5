// игровой персонаж
#pragma once
#include <string>
#include <vector>
#include "PlayerMemento.h"

class PlayerCharacter {
public:
    PlayerCharacter(std::string name, int level, int maxHp, int gold,
                    std::string location);

    void takeDamage(int hp);
    void heal(int hp);
    void addGold(int amount);
    bool spendGold(int amount);
    void addItem(const std::string& item);
    bool useHealthPotion();
    void moveTo(const std::string& location);
    bool isAlive() const;

    PlayerMemento saveState() const;                    // упаковать состояние
    void restoreState(const PlayerMemento& memento);    // восстановить состояние

    void printStatus(const std::string& title) const;

private:
    std::string name_;
    int level_;
    int hp_;
    int maxHp_;
    int gold_;
    std::vector<std::string> inventory_;
    std::string location_;
};
