// Опекун (Caretaker): хранит именованные сохранения.
#pragma once
#include <map>
#include <string>
#include "PlayerMemento.h"

enum class SlotName { QuickSave, AutoSave, ManualSlot1, ManualSlot2 };

std::string toString(SlotName slot);

class SaveSlotManager {
public:
    void save(SlotName slotName, const PlayerMemento& memento);
    const PlayerMemento& get(SlotName slotName) const;  // исключение, если слот пуст
    bool has(SlotName slotName) const;

private:
    std::map<SlotName, PlayerMemento> slots_;
};
