from math_utils import gcd, lcm
from number_properties import is_perfect


def main() -> None:
    a, b = 12, 18
    print(f"gcd({a}, {b}) = {gcd(a, b)}")
    print(f"lcm({a}, {b}) = {lcm(a, b)}")
    print(f"is_perfect(28) = {is_perfect(28)}")
    print(f"is_perfect(12) = {is_perfect(12)}")


if __name__ == "__main__":
    main()
