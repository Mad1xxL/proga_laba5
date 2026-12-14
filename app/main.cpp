#include <iostream>
#include <stdexcept>
#include <string>

#include "minesweeper.h"

namespace {

void printHelp() {
    std::cout << "Команды:" << std::endl
              << "  o строка столбец — открыть клетку" << std::endl
              << "  f строка столбец — поставить или снять флаг" << std::endl
              << "  q — закончить игру" << std::endl;
}

}

int main() {
    std::cout << "Игра «Сапёр»" << std::endl
              << "Размер поля: 9 x 9, количество мин: 10" << std::endl;

    Minesweeper game(9, 9, 10);
    printHelp();

    while (!game.won() && !game.lost()) {
        game.print();
        std::cout << std::endl << "Введите команду: ";
        char command = '\0';
        std::cin >> command;
        if (!std::cin || command == 'q') {
            break;
        }
        if (command == 'o' || command == 'f') {
            int row = 0;
            int column = 0;
            if (command == 'o') {
                std::cout << "Введите строку (номер по вертикали) и столбец "
                             "(номер по горизонтали): ";
            } else {
                std::cout << "Введите строку (номер по вертикали) и столбец "
                             "(номер по горизонтали) для флага: ";
            }
            std::cin >> row >> column;
            if (command == 'o') {
                game.open(row, column);
            } else {
                game.toggleFlag(row, column);
            }
        } else {
            std::cout << "Неизвестная команда." << std::endl;
            printHelp();
        }
    }

    if (game.won()) {
        std::cout << std::endl << "Победа! Все безопасные клетки открыты." << std::endl;
        game.print(true);
    } else if (game.lost()) {
        std::cout << std::endl << "Вы проиграли: открыта клетка с миной." << std::endl;
        game.print(true);
    } else {
        std::cout << std::endl << "Игра завершена." << std::endl;
    }
    return 0;
}
