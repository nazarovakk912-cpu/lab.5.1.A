#include "Progression.h"
#include <iostream>
#include <cmath>
#include <sstream>

// Конструктор без аргументів
Progression::Progression() : first(0), second(1) {}

// Конструктор ініціалізації
Progression::Progression(double f, double s) throw(ZeroRatioException) {
    first = f;
    SetSecond(s);
}

// Конструктор копіювання
Progression::Progression(const Progression& other) {
    first = other.first;
    second = other.second;
}

// Сеттер з перевіркою (генерує виняток-нащадок)
void Progression::SetSecond(double value) throw(ZeroRatioException) {
    if (value == 0) {
        throw ZeroRatioException("Помилка: Знаменник прогресії (r) не може дорівнювати нулю!");
    }
    second = value;
}

Progression& Progression::operator = (const Progression& other) {
    if (this != &other) {
        first = other.first;
        second = other.second;
    }
    return *this;
}

Progression::operator string() const {
    stringstream ss;
    ss << "a0: " << first << ", r: " << second;
    return ss.str();
}

// Префіксні: змінюють first
Progression& Progression::operator ++ () {
    ++first;
    return *this;
}
Progression& Progression::operator -- () {
    --first;
    return *this;
}

// Постфіксні: змінюють second
Progression Progression::operator ++ (int) {
    Progression temp(*this);
    second++;
    return temp;
}
Progression Progression::operator -- (int) {
    Progression temp(*this);
    if (second - 1 == 0) { // Захист від створення r=0 через декремент
        second = -1;
    }
    else {
        second--;
    }
    return temp;
}

double Progression::elementJ(int j) const {
    return first * pow(second, j);
}

// Метод для демонстрації bad_exception
void Progression::triggerBadException() throw(bad_exception*) {
    // Генеруємо стандартний виняток як вказівник
    throw new bad_exception();
}

ostream& operator << (ostream& out, const Progression& obj) {
    out << string(obj);
    return out;
}

istream& operator >> (istream& in, Progression& obj) throw(ZeroRatioException) {
    double f, s;
    cout << "Введіть перший елемент (a0): "; in >> f;
    cout << "Введіть знаменник (r): "; in >> s;
    obj.first = f;
    obj.SetSecond(s); // Може згенерувати ZeroRatioException
    return in;
}

// Реалізація зовнішньої функції (генерує власний виняток)
Progression makeProgression(double a0, double r) throw(ProgressionError) {
    if (r == 0) {
        throw ProgressionError("Критична помилка в makeProgression: знаменник (r) не може дорівнювати нулю!");
    }
    return Progression(a0, r);
}