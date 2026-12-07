#include <chrono>
#include <cmath>
#include <iomanip>
#include <iostream>

#ifdef _WIN32
#include <windows.h>
#endif

#include "geometry.h"
#include "power_utils.h"

constexpr int repetitions = 100000;

// Запускает один способ вычисления несколько раз и выводит среднее время вызова.
template <typename PowerFunction>
void measurePower(const char* label, PowerFunction power, long long base, int exponent) {
    // Чтение аргументов на каждой итерации сохраняет вычисления внутри измеряемого цикла.
    volatile long long measuredBase = base;
    volatile int measuredExponent = exponent;
    volatile long long result = 0;

    const auto start = std::chrono::steady_clock::now();
    for (int i = 0; i < repetitions; ++i) {
        result = power(measuredBase, measuredExponent);
    }
    const auto finish = std::chrono::steady_clock::now();

    const auto elapsed = std::chrono::duration<double, std::nano>(finish - start);
    std::cout << label << " = " << result
              << " (" << elapsed.count() / repetitions << " нс на вызов)\n";
}

// Вызывает выбранную функцию по номеру пункта меню.
int main() {
#ifdef _WIN32
    SetConsoleOutputCP(CP_UTF8);
#endif

    std::cout << std::fixed << std::setprecision(3);

    for (;;) {
        std::cout << "\n1. Площадь круга\n"
                     "2. Площадь прямоугольника\n"
                     "3. Площадь треугольника\n"
                     "4. Сравнение способов возведения в степень\n"
                     "0. Выход\n"
                     "Выберите пункт: ";

        int choice = 0;
        if (!(std::cin >> choice) || choice == 0) {
            break;
        }

        switch (choice) {
            case 1: {
                double radius;
                std::cout << "Введите радиус: ";
                if (!(std::cin >> radius)) {
                    std::cout << "Ошибка ввода. Введите число.\n";
                    return 1;
                }
                std::cout << "Площадь (π по умолчанию) = " << circleArea(radius) << '\n';
                std::cout << "Площадь (π = 3,14) = " << circleArea(radius, 3.14) << '\n';
                break;
            }
            case 2: {
                double width;
                double height;
                std::cout << "Введите ширину и высоту через пробел: ";
                if (!(std::cin >> width >> height)) {
                    std::cout << "Ошибка ввода. Введите число.\n";
                    return 1;
                }
                std::cout << "Площадь = " << rectangleArea(width, height) << '\n';
                break;
            }
            case 3: {
                double base;
                double height;
                std::cout << "Введите основание и высоту через пробел: ";
                if (!(std::cin >> base >> height)) {
                    std::cout << "Ошибка ввода. Введите число.\n";
                    return 1;
                }
                std::cout << "Площадь = " << triangleArea(base, height) << '\n';
                break;
            }
            case 4: {
                long long base;
                int exponent;
                std::cout << "Введите целое основание (от −10 до 10) и показатель степени (от 0 до 15) через пробел: ";
                if (!(std::cin >> base >> exponent)) {
                    std::cout << "Ошибка ввода. Введите число.\n";
                    return 1;
                }
                // Ограничения диапазона позволяют сравнить результаты всех трёх способов.
                if (base < -10 || base > 10 || exponent < 0 || exponent > 15) {
                    std::cout << "Числа выходят за допустимый диапазон.\n";
                    break;
                }

                const auto standardPower = [](long long value, int degree) {
                    return std::llround(std::pow(static_cast<double>(value), degree));
                };

                std::cout << "Число вызовов для каждого способа: " << repetitions << '\n';
                measurePower("Рекурсивный способ", power_rec, base, exponent);
                measurePower("Итеративный способ", power_iter, base, exponent);
                measurePower("Стандартная функция std::pow", standardPower, base, exponent);
                break;
            }
            default:
                std::cout << "Выберите число от 0 до 4.\n";
        }
    }

    return 0;
}
