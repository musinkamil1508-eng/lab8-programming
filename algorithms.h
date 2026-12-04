#ifndef ALGORITHMS_H
#define ALGORITHMS_H

#include <string>

// Из задания 1 (простые числа)
bool isPrime(int n);

// Из задания 2 (факториал)
long long factorial(int n);
long long factorialIter(int n);

// Из задания 3 (модуль)
int gcd(int a, int b);
int lcm(int a, int b);
bool isPerfect(int n);

// Из задания 4 (рекурсии)
int sumDigits(int n);
std::string reverseString(const std::string& s);
bool isPalindrome(const std::string& s);
int binarySearch(int arr[], int target, int low, int high);

#endif