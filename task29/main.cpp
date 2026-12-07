// паттерн Memento
#include <iostream>
#include <string>
#include "Demo.h"
#include "InputUtils.h"
#include "Menu.h"
#ifdef _WIN32
#include <windows.h>
#endif

int main(int argc, char** argv) {
#ifdef _WIN32
    SetConsoleOutputCP(CP_UTF8);
#endif
    if (argc > 1 && std::string(argv[1]) == "demo") {
        runDemo();
        return 0;
    }
    try {
        runMenu();
    } catch (const InputClosed&) {
        std::cout << "\nВвод завершён.\n";
    }
    return 0;
}
