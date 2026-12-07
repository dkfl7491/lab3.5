#include "Menu.h"
#include <iostream>
#include <stdexcept>
#include "InputUtils.h"
#include "PlayerCharacter.h"
#include "SaveSlotManager.h"

namespace {

void printMenu() {
    std::cout << "\n--- Меню ---\n"
                 "1 - Показать состояние героя\n"
                 "2 - Получить урон\n"
                 "3 - Выпить зелье лечения (нужен предмет \"Зелье лечения\")\n"
                 "4 - Найти золото\n"
                 "5 - Потратить золото\n"
                 "6 - Подобрать предмет\n"
                 "7 - Перейти в другую локацию\n"
                 "8 - Сохранить игру в слот\n"
                 "9 - Загрузить игру из слота\n"
                 "0 - Выход\n";
}

SlotName chooseSlot(const std::string& action) {
    std::cout << "Слот (" << action << "):\n"
                 "  1 - QuickSave\n"
                 "  2 - AutoSave\n"
                 "  3 - ManualSlot1\n"
                 "  4 - ManualSlot2\n";
    switch (readInt("Номер слота: ", 1, 4)) {
        case 1: return SlotName::QuickSave;
        case 2: return SlotName::AutoSave;
        case 3: return SlotName::ManualSlot1;
        default: return SlotName::ManualSlot2;
    }
}

} 

void runMenu() {
    std::cout << "=== Сохранение игры (паттерн Memento) ===\n";
    std::string name = readLine("Имя героя (Enter - \"Герой\"): ");
    if (name.empty()) name = "Герой";

    PlayerCharacter hero(name, 1, 100, 100, "Деревня");
    SaveSlotManager saves;
    hero.printStatus("Старт");

    while (true) {
        printMenu();
        int choice = readInt("Команда: ", 0, 9);
        if (choice == 0) break;

        // Погибший герой может только загрузиться
        if (!hero.isAlive() && choice >= 2 && choice <= 7) {
            std::cout << "Герой погиб! Доступна только загрузка (команда 9).\n";
            continue;
        }

        switch (choice) {
            case 1:
                break;
            case 2:
                hero.takeDamage(readInt("Сколько урона: ", 1, 100000));
                break;
            case 3:
                hero.useHealthPotion();
                break;
            case 4:
                hero.addGold(readInt("Сколько золота: ", 1, 1000000));
                break;
            case 5:
                hero.spendGold(readInt("Сколько потратить: ", 1, 1000000));
                break;
            case 6:
                hero.addItem(readNonEmpty("Название предмета: "));
                break;
            case 7:
                hero.moveTo(readNonEmpty("Название локации: "));
                break;
            case 8:
                saves.save(chooseSlot("сохранить"), hero.saveState());
                break;
            case 9:
                try {
                    hero.restoreState(saves.get(chooseSlot("загрузить")));
                    std::cout << "  >> Игра загружена\n";
                } catch (const std::runtime_error& e) {
                    std::cout << "Ошибка: " << e.what() << "\n";
                }
                break;
        }
        hero.printStatus("Состояние");
    }
    std::cout << "До свидания!\n";
}
