// FCPC 2026, First Contest, Problem E: Campus Kitchen
// Adapted from KUHAR, Croatian Regionals 2008.
#include <algorithm>
#include <iostream>
#include <limits>
#include <numeric>
#include <utility>
#include <vector>

struct Package {
    int size;
    int price;
};

struct Ingredient {
    int per_serving;
    int stock;
    Package cheaper, other;

    long long purchase_cost(long long servings) const {
        const long long needed = servings * per_serving - stock;
        if (needed <= 0) {
            return 0;
        }

        // At this count, packages of the other type can be replaced
        // with equal quantity at no greater cost.
        const int exchange = cheaper.size / std::gcd(cheaper.size, other.size);
        long long best = std::numeric_limits<long long>::max();
        for (int count = 0; count < exchange; ++count) {
            const long long remaining = std::max(0LL, needed - 1LL * count * other.size);
            const long long cheaper_count = (remaining + cheaper.size - 1) / cheaper.size;
            best = std::min(best, 1LL * count * other.price + cheaper_count * cheaper.price);
        }
        return best;
    }
};

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int ingredient_count, budget;
    std::cin >> ingredient_count >> budget;
    std::vector<Ingredient> ingredients(ingredient_count);
    for (auto& [per_serving, stock, cheaper, other] : ingredients) {
        std::cin >> per_serving >> stock
                 >> cheaper.size >> cheaper.price >> other.size >> other.price;
        if (cheaper.price * other.size > other.price * cheaper.size) {
            std::swap(cheaper, other);
        }
    }

    const auto affordable = [&](long long servings) {
        long long spent = 0;
        for (const Ingredient& ingredient : ingredients) {
            spent += ingredient.purchase_cost(servings);
            if (spent > budget) {
                return false;
            }
        }
        return true;
    };

    long long low = 0, high = 1;
    while (affordable(high)) {
        high *= 2;
    }
    while (high - low > 1) {
        const long long middle = low + (high - low) / 2;
        if (affordable(middle)) {
            low = middle;
        } else {
            high = middle;
        }
    }
    std::cout << low << '\n';
}
