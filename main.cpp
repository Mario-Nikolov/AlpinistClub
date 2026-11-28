#include "ClubManager.h"
#include "ConsoleUI.h"
#include <iostream>
#include <exception>

int main() {
    try {
        ClubManager club;
        club.loadData();

        ConsoleUI consoleUI(club);
        consoleUI.run();

    } catch (const std::exception& e) {
        std::cerr << "Application error: " << e.what() << "\n";
        return 1;
    }

    return 0;
}