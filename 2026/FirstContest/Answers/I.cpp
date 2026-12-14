// FCPC 2026, First Contest, Problem I: The Bracket Tree
// Based on the official centroid decomposition for Zagrade, COI 2017.
#include <algorithm>
#include <iostream>
#include <string>
#include <utility>
#include <vector>

class BracketPaths {
public:
    BracketPaths(std::vector<std::vector<int>> tree, const std::string& labels)
        : graph(std::move(tree)), weight(labels.size()), parent(labels.size()),
          size(labels.size()), removed(labels.size(), false),
          starts(labels.size() + 1), ends(labels.size() + 1) {
        for (std::size_t i = 0; i < labels.size(); ++i) {
            weight[i] = labels[i] == '(' ? 1 : -1;
        }
    }

    long long count() {
        std::vector<int> pending{0};
        long long answer = 0;
        while (!pending.empty()) {
            const int root = pending.back();
            pending.pop_back();
            const int center = centroid(root);
            answer += count_through(center);
            removed[center] = true;
            for (int neighbor : graph[center]) {
                if (!removed[neighbor]) {
                    pending.push_back(neighbor);
                }
            }
        }
        return answer;
    }

private:
    struct Walk {
        int node, previous;
        int total;        // Sum from the centroid's child to this node.
        int min_suffix;   // Minimum suffix including the empty suffix, with the centroid included in the walk.
        int max_suffix;   // Maximum suffix including the empty suffix, without the centroid.
    };

    struct Endpoint {
        int supply, demand;
    };

    int centroid(int root) {
        order.clear();
        order.push_back(root);
        parent[root] = -1;
        for (std::size_t i = 0; i < order.size(); ++i) {
            const int node = order[i];
            size[node] = 1;
            for (int next : graph[node]) {
                if (!removed[next] && next != parent[node]) {
                    parent[next] = node;
                    order.push_back(next);
                }
            }
        }
        for (auto it = order.rbegin(); it != order.rend(); ++it) {
            const int node = *it;
            if (parent[node] != -1) {
                size[parent[node]] += size[node];
            }
        }
        const int half = static_cast<int>(order.size()) / 2;
        int center = root;
        bool moved;
        do {
            moved = false;
            for (int next : graph[center]) {
                if (!removed[next] && parent[next] == center && size[next] > half) {
                    center = next;
                    moved = true;
                    break;
                }
            }
        } while (moved);
        return center;
    }

    long long count_through(int center) {
        std::fill_n(starts.begin(), order.size() + 1, 0);
        std::fill_n(ends.begin(), order.size() + 1, 0);
        ends[0] = 1; // The empty suffix represents a path ending at the centroid.
        const int center_weight = weight[center];
        if (center_weight == 1) {
            starts[1] = 1;
        }

        long long answer = 0;
        for (int neighbor : graph[center]) {
            if (removed[neighbor]) {
                continue;
            }
            branch.clear();
            walk.clear();
            const int first = weight[neighbor];
            walk.push_back({neighbor, center, first,
                std::min(0, std::min(0, center_weight) + first), std::max(0, first)});
            while (!walk.empty()) {
                const Walk current = walk.back();
                walk.pop_back();
                const int supply = current.min_suffix == 0 ? current.total + center_weight : -1;
                const int demand = current.max_suffix == 0 ? -current.total : -1;
                if (supply >= 0) {
                    answer += ends[supply];
                }
                if (demand >= 0) {
                    answer += starts[demand];
                }
                branch.push_back({supply, demand});
                for (int next : graph[current.node]) {
                    if (!removed[next] && next != current.previous) {
                        const int delta = weight[next];
                        walk.push_back({next, current.node, current.total + delta,
                            std::min(0, current.min_suffix + delta),
                            std::max(0, current.max_suffix + delta)});
                    }
                }
            }
            // Same-branch paths do not pass through this centroid.
            for (const auto& [supply, demand] : branch) {
                if (supply >= 0) {
                    ++starts[supply];
                }
                if (demand >= 0) {
                    ++ends[demand];
                }
            }
        }
        return answer;
    }

    std::vector<std::vector<int>> graph;
    std::vector<int> weight, parent, size;
    std::vector<bool> removed;
    std::vector<int> starts, ends, order;
    std::vector<Walk> walk;
    std::vector<Endpoint> branch;
};

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int n;
    std::string labels;
    std::cin >> n >> labels;
    std::vector<std::vector<int>> graph(n);
    for (int i = 1; i < n; ++i) {
        int u, v;
        std::cin >> u >> v;
        --u;
        --v;
        graph[u].push_back(v);
        graph[v].push_back(u);
    }
    std::cout << BracketPaths(std::move(graph), labels).count() << '\n';
}
