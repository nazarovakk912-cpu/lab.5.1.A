#pragma once
#include <string>
#include <iostream>
#include <exception>
#include <stdexcept>

using namespace std;

// --- 1. Власний виняток (не успадкований від стандартних) ---
class ProgressionError {
private:
    string message;
public:
    ProgressionError(string msg) : message(msg) {}
    string getMessage() const { return message; }
};

// --- 2. Виняток-нащадок від стандартного винятку ---
class ZeroRatioException : public invalid_argument {
public:
    ZeroRatioException(const string& msg) : invalid_argument(msg) {}
};

class Progression {
private:
    double first;  // a0
    double second; // r

public:
    // Конструктори зі специфікацією винятків
    Progression();
    Progression(double f, double s) throw(ZeroRatioException);
    Progression(const Progression& other);

    // Методи доступу
    double GetFirst() const { return first; }
    double GetSecond() const { return second; }
    void SetFirst(double value) { first = value; }

    // Сеттер зі специфікацією винятку
    void SetSecond(double value) throw(ZeroRatioException);

    // Операції (методи класу)
    Progression& operator = (const Progression& other);
    operator string() const;

    // Інкремент/Декремент
    Progression& operator ++ ();    // префіксний (first)
    Progression operator ++ (int);  // постфіксний (second)
    Progression& operator -- ();    // префіксний (first)
    Progression operator -- (int);  // постфіксний (second)

    // Дружні операції
    friend ostream& operator << (ostream& out, const Progression& obj);
    friend istream& operator >> (istream& in, Progression& obj) throw(ZeroRatioException);

    double elementJ(int j) const;

    // Метод для демонстрації bad_exception (передача за вказівником)
    void triggerBadException() throw(bad_exception*);
};

// Зовнішня функція зі специфікацією власного винятку
Progression makeProgression(double a0, double r) throw(ProgressionError);