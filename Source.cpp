#include <iostream> // Підключення бібліотеки для введення-виведення
#include <string> // Підключення бібліотеки для роботи з рядками
#include <fstream> // Підключення бібліотеки для роботи з файлами
#include <cctype> // Підключення бібліотеки для isprint()
#include <clocale> // Для налаштування локалі
#define NOMINMAX // Запобігає конфлікту з макросами min і max
#include <windows.h> // Підключення бібліотеки для роботи з Windows API

using namespace std; // Використання стандартного простору імен

int main()
{
    setlocale(LC_ALL, "ukr"); // Встановлюємо українську локаль
    SetConsoleCP(1251); // Налаштування кирилиці
    SetConsoleOutputCP(1251); // Виведення кирилиці

    char fname[80]; // Ім'я файлу
    fstream fs;
    string line; // Змінна для зчитування рядків

    cout << " Введіть ім'я файла => ";
    cin >> fname;
    cin.ignore(); // Очищаємо залишки в потоці

    // --- ЕТАП 1: Створення та запис у файл ---
    fs.open(fname, ios::out);
    if (!fs) {
        cerr << "Помилка відкривання файла для виведення" << endl;
        return 1;
    }

    cout << "*************************************************************" << endl;
    cout << " Введіть текст для файлу (для завершення введіть пустий рядок):" << endl;
    cout << "*************************************************************" << endl;

    while (true) {
        getline(cin, line);
        if (line.empty())
            break;
        fs << line << endl;
    }
    fs.close();

    // --- ЕТАП 2: Читання файлу та підрахунок символів ---
    fs.open(fname, ios::in);
    if (!fs) {
        cerr << "Помилка відкривання файла для введення" << endl;
        return 1;
    }

    long printableCount = 0;
    char c;

    while (fs.get(c))
    {
        // Тепер isprint() буде коректно працювати з кирилицею
        if (isprint(static_cast<unsigned char>(c))) {
            printableCount++;
        }
    }
    fs.close();

    cout << "*************************************************************" << endl;
    cout << " Аналіз файла '" << fname << "' завершено." << endl;
    cout << "*************************************************************" << endl;
    cout << " Загальна кількість символів, що можна роздрукувати: " << printableCount << endl;

    cout << endl;
    system("pause"); // Затримка
    return 0;
}