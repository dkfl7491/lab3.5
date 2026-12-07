#include "Demo.h"
#include <iostream>
#include "PlayerCharacter.h"
#include "SaveSlotManager.h"

void runDemo() {
    PlayerCharacter hero("Артур", 5, 100, 150, "Деревня");
    SaveSlotManager saves;

    std::cout << "=== Начало игры ===\n";
    hero.addItem("Зелье лечения");
    hero.addItem("Зелье лечения");
    hero.addItem("Меч");
    hero.printStatus("Старт");

    std::cout << "\n=== Быстрое сохранение ===\n";
    saves.save(SlotName::QuickSave, hero.saveState());

    std::cout << "\n=== Путь к подземелью ===\n";
    hero.moveTo("Тёмный лес");
    hero.addGold(40);
    std::cout << "Перед боем автосохранение:\n";
    saves.save(SlotName::AutoSave, hero.saveState());

    std::cout << "\n=== Бой с драконом ===\n";
    hero.takeDamage(60);
    hero.useHealthPotion();
    hero.takeDamage(55);
    hero.useHealthPotion();
    hero.spendGold(120);
    hero.takeDamage(80);
    hero.printStatus("После боя");

    std::cout << (hero.isAlive() ? "\nГерой решил загрузиться из QuickSave...\n"
                                 : "\nГерой погиб. Загружаем QuickSave...\n");
    hero.printStatus("До загрузки");
    hero.restoreState(saves.get(SlotName::QuickSave));
    hero.printStatus("После загрузки");

    std::cout << "\n=== Загрузка из пустого слота ===\n";
    try {
        hero.restoreState(saves.get(SlotName::ManualSlot1));
    } catch (const std::exception& e) {
        std::cout << "Ошибка: " << e.what() << "\n";
    }

    std::cout << "\n=== Загрузка AutoSave (перед боем) ===\n";
    hero.restoreState(saves.get(SlotName::AutoSave));
    hero.printStatus("AutoSave");
}
