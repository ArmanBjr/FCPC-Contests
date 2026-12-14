// FCPC 2026, First Contest, Problem F: Nima's Tunnel Challenge
// Adapted from FIREFLY, Croatian Regionals 2007.
#include <iostream>
#include <vector>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int panel_count, height;
    std::cin >> panel_count >> height;
    std::vector<int> changes(height + 2, 0);

    // Each panel contributes one hit to an inclusive interval of levels.
    for (int i = 0; i < panel_count; ++i) {
        int size;
        std::cin >> size;
        const bool floor_panel = (i % 2 == 0);
        const int first = floor_panel ? 1 : height - size + 1;
        const int last = floor_panel ? size : height;
        ++changes[first];
        --changes[last + 1];
    }

    int hits = 0;
    int minimum = panel_count + 1;
    int best_levels = 0;
    for (int level = 1; level <= height; ++level) {
        hits += changes[level];
        if (hits < minimum) {
            minimum = hits;
            best_levels = 1;
        } else if (hits == minimum) {
            ++best_levels;
        }
    }
    std::cout << minimum << ' ' << best_levels << '\n';
}
