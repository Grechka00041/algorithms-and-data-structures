#include <chrono>
#include <iostream>
#include <random>
#include <windows.h>
#include "DynamicArray.h"
#include "timSort.h"
#include <ctime>
using namespace std;

void menu() {
    cout << "\n=== Меню ===\n";
    cout << "1. Создать пустой массив\n";
    cout << "2. Заполнить вручную\n";
    cout << "3. Сгенерировать случайно\n";
    cout << "4. Добавить элемент\n";
    cout << "5. Удалить элемент по индексу\n";
    cout << "6. Просмотреть массив\n";
    cout << "7. Размер массива\n";
    cout << "8. Отсортировать (Timsort)\n";
    cout << "9. Выход\n";
    cout << "Выберите действие: ";
}

int main() {
    srand(static_cast<unsigned int>(std::time(nullptr)));
    SetConsoleOutputCP(CP_UTF8);
    DynamicArray arr = DynamicArray();
    menu();
    while (true) {
        int choice;
        cin >> choice;

        if (cin.fail()) {
            cin.clear();
            cin.ignore();
            cout << "Неверный ввод. Попробуйте снова.\n";
            continue;
        }

        switch (choice) {
            case 1: {
                arr.clear(); //that line is indeed causes a problem
                cout << "Массив создан (пустой)." << endl;
                break;
            }
            case 2: {
                arr.clear();
                cout << "Введите количество элементов: ";
                int n;
                cin >> n;
                for (int i = 0; i < n; i++) {
                    int val;
                    cout << "Элемент " << i + 1 << ": ";
                    cin >> val;
                    arr.add(val);
                }
                cout << "Массив заполнен вручную." << endl;
                break;
            }
            case 3: {
                arr.clear();
                cout << "Введите количество элементов: ";
                int n;
                cin >> n;
                for (int i = 0; i < n; ++i) {
                    int val = -10000 + std::rand() % 20001;
                    arr.add(val);
                }
                cout << "Сгенерировано " << n << " случайных чисел." << endl;
                break;
            }
            case 4: {
                int val;
                cout << "Введите значение: ";
                cin >> val;
                arr.add(val);
                cout << "Элемент добавлен." << endl;
                break;
            }
            case 5: {
                if (arr.isEmpty()) {
                    cout << "Массив пуст!\n";
                    break;
                }
                int idx;
                cout << "Введите индекс для удаления (0–" << arr.getSize() - 1 << "): ";
                cin >> idx;
                if (idx < 0 || idx >= arr.getSize()) {
                    cout << "Неверный индекс!\n";
                } else {
                    arr.remove(idx);
                    cout << "Элемент удалён." << endl;
                }
                break;
            }
            case 6: {
                if (arr.isEmpty()) {
                    cout << "Массив пуст." << endl;
                } else {
                    arr.print();
                    cout << endl;
                }
                break;
            }
            case 7: {
                cout << "Размер: " << arr.getSize() << endl;
                break;
            }
            case 8: {
                if (arr.isEmpty()) {
                    cout << "Массив пуст — сортировка не нужна." << endl;
                } else {
                    timSort sorter(arr);
                    auto start = chrono::high_resolution_clock::now();
                    sorter.sort();
                    auto end = chrono::high_resolution_clock::now();
                    auto duration = chrono::duration_cast<chrono::nanoseconds>(end - start);
                    cout << "Массив отсортирован!" << endl;
                    cout << "Время сортировки: " << duration.count() << " нс" << endl;
                }
                break;
            }
            case 9:
                cout << "Выход." << endl;
                return 0;
            default:
                cout << "Неверный выбор. Попробуйте снова." << endl;
        }
    }
}