// FCPC 2026, First Contest, Problem C: Color Cards
// Based on the official COCI 2026/2027 Round 1 solution for Karte.
#include <algorithm>
#include <iostream>
#include <numeric>
#include <vector>

class ColorComponents {
public:
    explicit ColorComponents(int color_count)
        : parent(color_count + 1), colors(color_count + 1, 1),
          cards(color_count + 1, 0) {
        std::iota(parent.begin(), parent.end(), 0);
    }

    int add_card(int front, int back) {
        int first = find(front);
        int second = find(back);
        visible -= contribution(first);
        if (first != second) {
            visible -= contribution(second);
            if (colors[first] < colors[second]) {
                std::swap(first, second);
            }
            parent[second] = first;
            colors[first] += colors[second];
            cards[first] += cards[second];
        }
        ++cards[first];
        visible += contribution(first);
        return visible;
    }

private:
    int find(int color) {
        while (parent[color] != color) {
            parent[color] = parent[parent[color]];
            color = parent[color];
        }
        return color;
    }

    int contribution(int root) const {
        // A tree can show one color per card. A component with a cycle
        // can use the cycle and an attached forest to show every color.
        return std::min(colors[root], cards[root]);
    }

    std::vector<int> parent, colors, cards;
    int visible = 0;
};

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int n;
    std::cin >> n;
    constexpr int max_color = 100'000;
    ColorComponents components(max_color);
    for (int i = 0; i < n; ++i) {
        int front, back;
        std::cin >> front >> back;
        std::cout << components.add_card(front, back)
                  << (i + 1 == n ? '\n' : ' ');
    }
}
