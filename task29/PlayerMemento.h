// Снимок (Memento): неизменяемая копия состояния героя.
#pragma once
#include <string>
#include <vector>

class PlayerCharacter;

class PlayerMemento {
    friend class PlayerCharacter;

    int level_;
    int hp_;
    int maxHp_;
    int gold_;
    std::vector<std::string> inventory_;
    std::string location_;

    PlayerMemento(int level, int hp, int maxHp, int gold,
                  std::vector<std::string> inventory, std::string location)
        : level_(level), hp_(hp), maxHp_(maxHp), gold_(gold),
          inventory_(std::move(inventory)), location_(std::move(location)) {}
};
