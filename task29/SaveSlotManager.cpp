#include "SaveSlotManager.h"
#include <iostream>
#include <stdexcept>

std::string toString(SlotName slot) {
    switch (slot) {
        case SlotName::QuickSave:   return "QuickSave";
        case SlotName::AutoSave:    return "AutoSave";
        case SlotName::ManualSlot1: return "ManualSlot1";
        case SlotName::ManualSlot2: return "ManualSlot2";
    }
    return "?";
}

void SaveSlotManager::save(SlotName slotName, const PlayerMemento& memento) {
    // у снимка нет конструктора по умолчанию, поэтому insert_or_assign
    slots_.insert_or_assign(slotName, memento);
    std::cout << "  >> Сохранено в слот " << toString(slotName) << "\n";
}

const PlayerMemento& SaveSlotManager::get(SlotName slotName) const {
    auto it = slots_.find(slotName);
    if (it == slots_.end())
        throw std::runtime_error("Слот " + toString(slotName) + " пуст");
    return it->second;
}

bool SaveSlotManager::has(SlotName slotName) const {
    return slots_.count(slotName) > 0;
}
