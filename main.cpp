#include <iostream>
#include <string>
#include <chrono>
#include <cmath>
#include "math_utils.h"
#include "algorithms.h"
#include "geometry.h"
#include "power_utils.h"

using namespace std;

void comparePower() {
    long long base;
    int exp;
    cout << "Введите основание и степень (например, 2 10): ";
    cin >> base >> exp;

    auto start = chrono::high_resolution_clock::now();
    long long res_rec = power_rec(base, exp);
    auto end = chrono::high_resolution_clock::now();
    auto dur_rec = chrono::duration_cast<chrono::nanoseconds>(end - start).count();

    start = chrono::high_resolution_clock::now();
    long long res_iter = power_iter(base, exp);
    end = chrono::high_resolution_clock::now();
    auto dur_iter = chrono::duration_cast<chrono::nanoseconds>(end - start).count();

    start = chrono::high_resolution_clock::now();
    long long res_std = (long long)pow(base, exp);
    end = chrono::high_resolution_clock::now();
    auto dur_std = chrono::duration_cast<chrono::nanoseconds>(end - start).count();

    cout << "\nРезультаты:\n";
    cout << "Рекурсивная: " << res_rec << " (" << dur_rec << " нс)\n";
    cout << "Итеративная: " << res_iter << " (" << dur_iter << " нс)\n";
    cout << "std::pow:    " << res_std << " (" << dur_std << " нс)\n";
}

int main() {
    int choice;
    do {
        cout << "\n========= ГЛАВНОЕ МЕНЮ =========\n";
        cout << "--- Лабораторные задания ---\n";
        cout << "1. Проверка на простое число (isPrime)\n";
        cout << "2. Вычисление факториала (рекурсия/итерация)\n";
        cout << "3. Математические функции (gcd, lcm, isPerfect)\n";
        cout << "4. Рекурсивные алгоритмы (сумма цифр, реверс, палиндром, поиск)\n";
        cout << "--- Самостоятельная работа ---\n";
        cout << "5. Площадь круга\n";
        cout << "6. Площадь прямоугольника\n";
        cout << "7. Площадь треугольника\n";
        cout << "8. Сравнение возведения в степень\n";
        cout << "0. Выход\n";
        cout << "================================\n";
        cout << "Выбор: ";
        
        if (!(cin >> choice)) {
            cin.clear();
            cin.ignore(10000, '\n');
            cout << "Ошибка ввода. Введите число.\n";
            continue;
        }

        switch (choice) {
            case 1: {
                int n; cout << "Число: "; cin >> n;
                cout << (isPrime(n) ? "Простое" : "Не простое") << "\n";
                break;
            }
            case 2: {
                int n; cout << "Число: "; cin >> n;
                cout << "Рекурсивно: " << factorial(n) << "\n";
                cout << "Итеративно: " << factorialIter(n) << "\n";
                break;
            }
            case 3: {
                int a, b; cout << "Два числа (a и b): "; cin >> a >> b;
                cout << "gcd(" << a << ", " << b << ") = " << gcd(a, b) << "\n";
                cout << "lcm(" << a << ", " << b << ") = " << lcm(a, b) << "\n";
                cout << "isPerfect(" << a << ") = " << (isPerfect(a) ? "True" : "False") << "\n";
                break;
            }
            case 4: {
                int arr[5] = {1, 2, 3, 4, 5};
                cout << "sumDigits(12345): " << sumDigits(12345) << "\n";
                cout << "reverseString(Python): " << reverseString("Python") << "\n";
                cout << "isPalindrome(racecar): " << (isPalindrome("racecar") ? "True" : "False") << "\n";
                cout << "binarySearch(3): " << binarySearch(arr, 3, 0, 4) << "\n";
                break;
            }
            case 5: {
                double r; cout << "Радиус: "; cin >> r;
                cout << "Площадь круга: " << circleArea(r) << "\n";
                break;
            }
            case 6: {
                double w, h; cout << "Ширина и высота: "; cin >> w >> h;
                cout << "Площадь прямоугольника: " << rectangleArea(w, h) << "\n";
                break;
            }
            case 7: {
                double b, h; cout << "Основание и высота: "; cin >> b >> h;
                cout << "Площадь треугольника: " << triangleArea(b, h) << "\n";
                break;
            }
            case 8: 
                comparePower(); 
                break;
            case 0: 
                cout << "Выход из программы.\n"; 
                break;
            default: 
                cout << "Неверный пункт меню.\n";
        }
    } while (choice != 0);

    return 0;
}