#include <fstream>
#include <iostream>
#include <stdexcept>
#include <string>

// Проверяем строку и возвращаем число от 1 до 100.
int parseNumber(const std::string& text) {
    // Разрешаем пробелы и табуляцию по краям строки.
    // start и end — позиции первого и последнего непробельных символов.
    const auto start = text.find_first_not_of(" \t");
    // npos означает, что нужный символ не найден: ввод пустой.
    if (start == std::string::npos) {
        throw std::invalid_argument("Строка пустая.");
    }
    const auto end = text.find_last_not_of(" \t");
    // Между границами строки допускаем только цифры от 0 до 9.
    for (auto i = start; i <= end; ++i) {
        if (text[i] < '0' || text[i] > '9') {
            throw std::invalid_argument("Введите целое число цифрами.");
        }
    }
    // Проверяем диапазон на каждом шаге, чтобы избежать переполнения.
    int number = 0;
    for (auto i = start; i <= end; ++i) {
        // Например, для '4' и '2' получим сначала 4, затем 4 * 10 + 2.
        number = number * 10 + (text[i] - '0');
        if (number > 100) {
            throw std::out_of_range("Число должно быть от 1 до 100.");
        }
    }
    // Из неотрицательных чисел ниже нижней границы остаётся только ноль.
    if (number < 1) {
        throw std::out_of_range("Число должно быть от 1 до 100.");
    }
    return number;
}
bool logError(const std::string& message) {
    // Режим app дописывает новую запись в конец журнала.
    std::ofstream file("zad5_errors.log", std::ios::app);
    file << "ERROR: " << message << '\n';
    file.close();
    // true означает, что запись и закрытие файла прошли успешно.
    return !file.fail();
}
int main() {
    std::string text;
    // Повторяем ввод, пока не получим корректное число.
    while (true) {
        std::cout << "Введи целое число от 1 до 100: ";
        // Читаем всю строку, чтобы заметить лишние символы после числа.
        // Если пользователь закрыл ввод (Ctrl+D на Mac), завершаем программу.
        if (!std::getline(std::cin, text)) {
            std::cout << "\nВвод завершён.\n";
            return 0;
        }
        try {
            // Если проверка вернёт число, выводим его и завершаем программу.
            int number = parseNumber(text);
            std::cout << "Принято: " << number << '\n';
            return 0;
        } catch (const std::logic_error& error) {
            // Сюда попадаем, если parseNumber вызвала throw.
            // Здесь ловим и неверный формат, и выход за диапазон.
            std::cout << "Ошибка: " << error.what() << '\n';
            // what() возвращает сообщение исключения для вывода и журнала.
            if (!logError(error.what())) {
                std::cerr << "Не удалось записать ошибку в журнал.\n";
            }
        }
    }
}