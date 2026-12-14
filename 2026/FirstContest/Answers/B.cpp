// FCPC 2026, First Contest, Problem B: Arman's Number Machine
#include <iostream>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    constexpr long long modulus = 1'000'000'007;
    long long value;
    int command_count;
    std::cin >> value >> command_count;

    for (int i = 0; i < command_count; ++i) {
        char operation;
        long long operand;
        std::cin >> operation >> operand;
        switch (operation) {
            case '+': value += operand; break;
            case '-': value -= operand; break;
            case '*': value *= operand; break;
        }
        value %= modulus;
        if (value < 0) {
            value += modulus;
        }
    }

    std::cout << value << '\n';
}
