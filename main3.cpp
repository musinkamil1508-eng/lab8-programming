#include <iostream>
#include "math_utils.h"

int main() {
    const int a = 12;
    const int b = 18;

    std::cout << "gcd(" << a << ", " << b << ") = " << gcd(a, b) << '\n';
    std::cout << "lcm(" << a << ", " << b << ") = " << lcm(a, b) << '\n';

    std::cout << std::boolalpha;
    std::cout << "isPerfect(28) = " << isPerfect(28) << '\n';
    std::cout << "isPerfect(12) = " << isPerfect(12) << '\n';

    return 0;
}