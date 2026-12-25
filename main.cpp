#include <iostream>
#include <limits>
#include <string>
#include <vector>
#include <Windows.h>
#include "BSTree.hpp"

// safe read int from user
bool read_int(int &value) {
    if (std::cin >> value) return true;
    std::cin.clear();
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    return false;
}

// print all menu buttons
void show_menu(const bst::BSTree &tree) {

    std::cout << "\n===== Меню бинарного дерева =====\n";
    std::cout << "Текущее дерево (inorder): ";
    if (tree.empty()) std::cout << "(пусто)";
    else std::cout << tree;
    std::cout << "\n---------------------------------\n";
    std::cout << "1. Добавить число\n";
    std::cout << "2. Удалить число\n";
    std::cout << "3. Найти число\n";
    std::cout << "4. Очистить дерево\n";
    std::cout << "5. Прямой обход (PREorder)\n";
    std::cout << "6. Симметричный обход (INorder)\n";
    std::cout << "7. Обратный обход (POSTorder)\n";
    std::cout << "8. Слить N деревьев\n";
    std::cout << "9. Сохранить в файл\n";
    std::cout << "10. Загрузить из файла\n";
    std::cout << "0. Выход\n";
    std::cout << "Ваш выбор: ";
}

int main() {
    SetConsoleOutputCP(CP_UTF8);
    SetConsoleCP(CP_UTF8);

    bst::BSTree tree;
    int choice = -1;

    do {
        show_menu(tree);
        if (!read_int(choice)) {
            if (std::cin.eof()) break;
            std::cout << "Ошибка: нужно целое число!\n";
            choice = -1;
            continue;
        }

        if (choice == 1) {
            int num;
            std::cout << "Введите число для добавления: ";
            if (!read_int(num)) {
                std::cout << "Ошибка: некорректное число!\n";
                continue;
            }
            tree.add_uzel(num);
            std::cout << "Добавлено: " << num << '\n';
        } else if (choice == 2) {
            int num;
            std::cout << "Введите число для удаления: ";
            if (!read_int(num)) {
                std::cout << "Ошибка: некорректное число!\n";
                continue;
            }
            tree.remove_uzel(num);
            std::cout << "Удаление выполнено: " << num << '\n';
        } else if (choice == 3) {
            int num;
            std::cout << "Введите число для поиска: ";
            if (!read_int(num)) {
                std::cout << "Ошибка: некорректное число!\n";
                continue;
            }
            if (tree.find_uzel(num)) std::cout << "ДА, число найдено: " << num << '\n';
            else std::cout << "НЕТ, число не найдено: " << num << '\n';
        } else if (choice == 4) {
            tree.clear_Tree();
            std::cout << "Дерево очищено.\n";
        } else if (choice == 5) {
            std::cout << "PREorder: ";
            if (tree.empty()) std::cout << "(пусто)";
            else tree.print_PREorder();
            std::cout << '\n';
        } else if (choice == 6) {
            std::cout << "INorder: ";
            if (tree.empty()) std::cout << "(пусто)";
            else tree.print_INorder();
            std::cout << '\n';
        } else if (choice == 7) {
            std::cout << "POSTorder: ";
            if (tree.empty()) std::cout << "(пусто)";
            else tree.print_POSTorder();
            std::cout << '\n';
        } else if (choice == 8) {
            int n;
            std::cout << "Сколько деревьев слить: ";
            if (!read_int(n) || n <= 0) {
                std::cout << "Ошибка: нужно число > 0!\n";
                continue;
            }
            std::vector<bst::BSTree> others;
            for (int i = 0; i < n; ++i) {
                int count;
                std::cout << "Дерево " << (i + 1) << ", сколько чисел: ";
                if (!read_int(count) || count < 0) {
                    std::cout << "Ошибка: некорректное количество, пропускаю дерево.\n";
                    continue;
                }
                bst::BSTree temp;
                for (int j = 0; j < count; ++j) {
                    int val;
                    std::cout << "  число " << (j + 1) << ": ";
                    if (!read_int(val)) {
                        std::cout << "  Ошибка: некорректное число, пропускаю.\n";
                        continue;
                    }
                    temp.add_uzel(val);
                }
                others.push_back(temp);
            }
            tree.input_Many_Tree(others);
            std::cout << "Слияние готово!\n";
        } else if (choice == 9) {
            std::string filename;
            std::cout << "Введите имя файла: ";
            std::cin >> filename;
            if (tree.save_to_file(filename)) std::cout << "Сохранено в " << filename << '\n';
            else std::cout << "Ошибка: не удалось открыть файл!\n";
        } else if (choice == 10) {
            std::string filename;
            std::cout << "Введите имя файла: ";
            std::cin >> filename;
            if (tree.load_from_file(filename)) std::cout << "Загружено из " << filename << '\n';
            else std::cout << "Ошибка: не удалось открыть файл!\n";
        } else if (choice == 0) {
            std::cout << "Выход!\n";
        } else {
            std::cout << "Ошибка: нет такого пункта меню!\n";
        }
    } while (choice != 0);

    return 0;
}
