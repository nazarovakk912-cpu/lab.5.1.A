#include <iostream>
#include <exception>
#include "Progression.h"

using namespace std;

// Структури для перевірки розміру з вирівнюванням та без
struct NormalSize {
    double f;
    double s;
};

#pragma pack(push, 1)
struct PackedSize {
    double f;
    double s;
};
#pragma pack(pop)

int main() {
    cout << "=== Тест 1: Власний виняток (передача ЗА ЗНАЧЕННЯМ) ===" << endl;
    try {
        // Викличе ProgressionError, оскільки r = 0
        Progression p1 = makeProgression(5.0, 0.0);
    }
    catch (ProgressionError e) {
        cout << "[Перехоплено ЗА ЗНАЧЕННЯМ]: " << e.getMessage() << endl;
    }

    cout << "\n=== Тест 2: Виняток-нащадок (передача ЗА ПОСИЛАННЯМ) ===" << endl;
    try {
        Progression p2;
        // Викличе ZeroRatioException
        p2.SetSecond(0.0);
    }
    catch (const ZeroRatioException& e) {
        cout << "[Перехоплено ЗА ПОСИЛАННЯМ]: " << e.what() << endl;
    }

    cout << "\n=== Тест 3: Стандартний виняток (передача ЗА ВКАЗІВНИКОМ) ===" << endl;
    try {
        Progression p3(2.0, 3.0);
        // Згенерує вказівник на bad_exception
        p3.triggerBadException();
    }
    catch (bad_exception* e) {
        cout << "[Перехоплено ЗА ВКАЗІВНИКОМ]: Зловлено bad_exception! (" << e->what() << ")" << endl;
        delete e; // Обов'язково звільняємо пам'ять!
    }

    cout << "\n=== Тест 4: Нормальна робота та масив об'єктів ===" << endl;
    try {
        Progression p4 = makeProgression(2.0, 2.0);
        cout << "Об'єкт успішно створено: " << p4 << endl;
        cout << "Елемент a(4) = " << p4.elementJ(4) << endl;
        cout << "Елемент a(7) = " << p4.elementJ(7) << endl;

        Progression arr[2];
        for (int i = 0; i < 2; i++) {
            cout << "\nВведіть дані для прогресії " << i + 1 << ":" << endl;
            cin >> arr[i];
        }

        cout << "\nРезультати масиву:" << endl;
        for (int i = 0; i < 2; i++) {
            cout << "Прогресія " << i + 1 << ": " << arr[i] << endl;
        }

    }
    catch (const exception& e) {
        cout << "Перехоплено загальний виняток: " << e.what() << endl;
    }

    // Розмір класу
    cout << "\n--- Аналіз розміру пам'яті ---" << endl;
    cout << "Розмір класу Progression: " << sizeof(Progression) << " байт" << endl;
    cout << "Розмір без #pragma pack: " << sizeof(NormalSize) << " байт" << endl;
    cout << "Розмір з #pragma pack(1): " << sizeof(PackedSize) << " байт" << endl;

    return 0;
}