#include "power_utils.h"

// Рекурсивная версия
long long power_rec(long long base, int exp) {
    if (exp == 0) return 1;
    if (exp % 2 == 0) {
        long long half = power_rec(base, exp / 2);
        return half * half;
    }
    return base * power_rec(base, exp - 1);
}

// Итеративная версия
long long power_iter(long long base, int exp) {
    long long result = 1;
    for (int i = 0; i < exp; ++i) {
        result *= base;
    }
    return result;
}