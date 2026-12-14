// FCPC 2026, First Contest, Problem H: Campus Bytecode
// Adapted from NOP, Croatian Regionals 2009.
#include <iostream>
#include <string>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    std::string program;
    std::cin >> program;
    int address = 0;
    int padding = 0;
    for (char byte : program) {
        if ('A' <= byte && byte <= 'Z') {
            const int needed = (4 - address % 4) % 4;
            padding += needed;
            address += needed;
        }
        ++address;
    }

    std::cout << padding << '\n';
}
