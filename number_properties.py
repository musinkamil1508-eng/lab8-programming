def is_prime(n: int) -> bool:
    if n < 2:
        return False

    divisor = 2
    while divisor * divisor <= n:
        if n % divisor == 0:
            return False
        divisor += 1

    return True


def is_perfect(n: int) -> bool:
    if n < 2:
        return False

    total = 1
    divisor = 2
    while divisor * divisor <= n:
        if n % divisor == 0:
            paired_divisor = n // divisor
            total += divisor
            # У полного квадрата два делителя в этой паре совпадают.
            if divisor != paired_divisor:
                total += paired_divisor
        divisor += 1

    return total == n
