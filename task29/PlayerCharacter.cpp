#include "PlayerCharacter.h"
#include <algorithm>
#include <iostream>

PlayerCharacter::PlayerCharacter(std::string name, int level, int maxHp,
                                 int gold, std::string location)
    : name_(std::move(name)), level_(level), hp_(maxHp), maxHp_(maxHp),
      gold_(gold), location_(std::move(location)) {}

void PlayerCharacter::takeDamage(int hp) {
    hp_ = std::max(0, hp_ - hp);
    std::cout << "  " << name_ << " получает урон: -" << hp << " HP\n";
}

void PlayerCharacter::heal(int hp) {
    hp_ = std::min(maxHp_, hp_ + hp);
    std::cout << "  " << name_ << " лечится: +" << hp << " HP\n";
}

void PlayerCharacter::addGold(int amount) {
    gold_ += amount;
    std::cout << "  " << name_ << " находит золото: +" << amount << "\n";
}

bool PlayerCharacter::spendGold(int amount) {
    if (amount > gold_) {
        std::cout << "  Не хватает золота (нужно " << amount << ")\n";
        return false;
    }
    gold_ -= amount;
    std::cout << "  " << name_ << " тратит золото: -" << amount << "\n";
    return true;
}

void PlayerCharacter::addItem(const std::string& item) {
    inventory_.push_back(item);
    std::cout << "  " << name_ << " подбирает предмет: " << item << "\n";
}

bool PlayerCharacter::useHealthPotion() {
    auto it = std::find(inventory_.begin(), inventory_.end(), "Зелье лечения");
    if (it == inventory_.end()) {
        std::cout << "  Зелий лечения нет!\n";
        return false;
    }
    inventory_.erase(it);
    heal(30);
    return true;
}

void PlayerCharacter::moveTo(const std::string& location) {
    location_ = location;
    std::cout << "  " << name_ << " переходит в локацию: " << location_ << "\n";
}

bool PlayerCharacter::isAlive() const { return hp_ > 0; }

PlayerMemento PlayerCharacter::saveState() const {
    return PlayerMemento(level_, hp_, maxHp_, gold_, inventory_, location_);
}

void PlayerCharacter::restoreState(const PlayerMemento& m) {
    level_ = m.level_;
    hp_ = m.hp_;
    maxHp_ = m.maxHp_;
    gold_ = m.gold_;
    inventory_ = m.inventory_;
    location_ = m.location_;
}

void PlayerCharacter::printStatus(const std::string& title) const {
    std::cout << "[" << title << "] " << name_ << ": уровень " << level_
              << ", HP " << hp_ << "/" << maxHp_ << ", золото " << gold_
              << ", локация \"" << location_ << "\", инвентарь: ";
    if (inventory_.empty()) std::cout << "пусто";
    for (size_t i = 0; i < inventory_.size(); ++i)
        std::cout << (i ? ", " : "") << inventory_[i];
    std::cout << (isAlive() ? "" : "  (ГЕРОЙ ПОГИБ)") << "\n";
}
