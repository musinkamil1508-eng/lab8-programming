#include <iostream>
#include <string>

int sumDigits(int n) {
    if (n < 10) return n;
    return n % 10 + sumDigits(n / 10);
}

std::string reverseString(const std::string& s) {
    if (s.length() <= 1) return s;
    return reverseString(s.substr(1)) + s[0];
}

bool isPalindrome(const std::string& s) {
    if (s.length() <= 1) return true;
    if (s[0] != s.back()) return false;
    return isPalindrome(s.substr(1, s.length() - 2));
}

int binarySearch(int arr[], int target, int low, int high) {
    if (low > high) return -1;
    int mid = (low + high) / 2;
    if (arr[mid] == target) return mid;
    if (arr[mid] < target) return binarySearch(arr, target, mid + 1, high);
    return binarySearch(arr, target, low, mid - 1);
}

int main() {
    std::cout << sumDigits(12345) << "\n";       // 15
    std::cout << reverseString("Python") << "\n"; // nohtyP
    std::cout << isPalindrome("racecar") << "\n"; // 1
    int arr[] = {1, 2, 3, 4, 5};
    std::cout << binarySearch(arr, 3, 0, 4) << "\n"; // 2
    return 0;
}