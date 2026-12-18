from factorization import prime_factors
from number_properties import is_perfect, is_prime


def main() -> None:
    try:
        n = int(input("Введите натуральное число: "))
        if n < 1:
            raise ValueError("Число должно быть положительным")
    except ValueError as error:
        print("Ошибка:", error)
        return

    print("\nРезультаты анализа числа:", n)
    print("-" * 40)
    print("Простое число:", "Да" if is_prime(n) else "Нет")
    print("Совершенное число:", "Да" if is_perfect(n) else "Нет")

    factors = prime_factors(n)
    if factors:
        print("Простые множители:", " * ".join(map(str, factors)))
    else:
        print("Простые множители отсутствуют")


if __name__ == "__main__":
    main()
