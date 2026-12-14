// FCPC 2026, First Contest, Problem A: Lab Check-In
#include <iostream>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int student_count, deadline;
    std::cin >> student_count >> deadline;

    int admitted = 0;
    int late = 0;
    for (int i = 0; i < student_count; ++i) {
        int arrival;
        std::cin >> arrival;
        if (arrival <= deadline) {
            ++admitted;
        } else {
            ++late;
        }
    }

    std::cout << admitted << ' ' << late << '\n';
}
