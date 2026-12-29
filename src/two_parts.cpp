#include <iostream>
#include <cmath>

__attribute__((noinline)) double small_part() {
    double sum = 0.0;
    for (int i = 1; i <= 100000000; i++) {
        sum = sum + std::sqrt(i);
    }
    return sum;
}

__attribute__((noinline)) double big_part() {
    double sum = 0.0;
    for (int i = 1; i <= 900000000; i++) {
        sum = sum + std::sqrt(i);
    }
    return sum;
}

int main() {
    std::cout << small_part() << "\n";
    std::cout << big_part() << "\n";
    return 0;
}