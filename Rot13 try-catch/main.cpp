#include <iostream>
#include <string>
#include <limits>
#include "ROT13.h"
#include "ErrorLogger.h"

using namespace std;

void showMenu() {
    cout << "\n========== ШИФР ROT13 ==========\n";
    cout << "1. Зашифровать текст (ввод с клавиатуры)\n";
    cout << "2. Расшифровать текст (ввод с клавиатуры)\n";
    cout << "3. Зашифровать файл\n";
    cout << "4. Расшифровать файл\n";
    cout << "5. Выйти\n";
    cout << "Выберите действие: ";
}

int main() {
    setlocale(LC_ALL, "Russian");
    ROT13 cipher;
    int choice = 0;

    do {
        showMenu();

        // Проверка корректности ввода без исключений
        if (!(cin >> choice)) {
            // Если ввели не число
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "Ошибка: Неверное значение. Введите число от 1 до 5.\n";
            ErrorLogger::log("Неверное значение (ввод не числа)");
            continue; // показать меню снова
        }

        cin.ignore(); // очищаем буфер

        if (choice < 1 || choice > 5) {
            cout << "Ошибка: Неверное значение. Введите число от 1 до 5.\n";
            ErrorLogger::log("Неверное значение (вне диапазона 1-5)");
            continue;
        }

        // Обработка выбора
        switch (choice) {
        case 1: {
            cout << "Введите текст: ";
            string text;
            getline(cin, text);
            cout << "Зашифровано: " << cipher.encrypt(text) << "\n";
            break;
        }
        case 2: {
            cout << "Введите текст: ";
            string text;
            getline(cin, text);
            cout << "Расшифровано: " << cipher.decrypt(text) << "\n";
            break;
        }
        case 3: {
            string inputFile, outputFile;
            cout << "Входной файл: ";
            cin >> inputFile;
            cout << "Выходной файл: ";
            cin >> outputFile;
            try {
                cipher.processFile(inputFile, outputFile, "encrypt");
                cout << "Файл зашифрован\n";
            }
            catch (const exception& e) {
                ErrorLogger::logException(e, "шифрование файла");
                cout << "Ошибка при шифровании файла: " << e.what() << "\n";
            }
            break;
        }
        case 4: {
            string inputFile, outputFile;
            cout << "Входной файл: ";
            cin >> inputFile;
            cout << "Выходной файл: ";
            cin >> outputFile;
            try {
                cipher.processFile(inputFile, outputFile, "decrypt");
                cout << "Файл расшифрован\n";
            }
            catch (const exception& e) {
                ErrorLogger::logException(e, "расшифровка файла");
                cout << "Ошибка при расшифровке файла: " << e.what() << "\n";
            }
            break;
        }
        case 5:
            cout << "До свидания!\n";
            break;
        }
    } while (choice != 5);

    return 0;
}