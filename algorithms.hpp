#ifndef COMPETITIVE_PROGRAMMING_CPP_ALGORITHMS_HPP
#define COMPETITIVE_PROGRAMMING_CPP_ALGORITHMS_HPP

#include <algorithm>
#include <cstdint>
#include <functional>
#include <limits>
#include <numeric>
#include <queue>
#include <stdexcept>
#include <utility>
#include <vector>

namespace cp {
using i64 = std::int64_t;
using Graph = std::vector<std::vector<int>>;
using WeightedGraph = std::vector<std::vector<std::pair<int, i64>>>;
inline constexpr i64 INF = std::numeric_limits<i64>::max();

// All vertices use zero-based integer indices. Validate input before searching.
inline void check_vertex(int vertex, int n) {
    if (vertex < 0 || vertex >= n) throw std::out_of_range("vertex");
}

// O(V+E) time, O(V) extra space. Unreachable vertices have distance -1.
inline std::vector<int> bfs(const Graph& graph, int source) {
    const int n = static_cast<int>(graph.size());
    check_vertex(source, n);
    std::vector<int> distance(n, -1);
    std::queue<int> todo;
    distance[source] = 0;
    todo.push(source);
    while (!todo.empty()) {
        const int u = todo.front();
        todo.pop();
        for (int v : graph[u]) {
            check_vertex(v, n);
            if (distance[v] != -1) continue;
            distance[v] = distance[u] + 1;
            todo.push(v);
        }
    }
    return distance;
}

// O((V+E) log(max(2,E))) time, O(V+E) extra space with a lazy heap.
// Requires nonnegative weights. INF means unreachable or distance >= INT64_MAX.
inline std::vector<i64> dijkstra(const WeightedGraph& graph, int source) {
    const int n = static_cast<int>(graph.size());
    check_vertex(source, n);
    for (const auto& edges : graph) {
        for (const auto& [v, w] : edges) {
            check_vertex(v, n);
            if (w < 0) throw std::invalid_argument("negative edge weight");
        }
    }
    std::vector<i64> distance(n, INF);
    using State = std::pair<i64, int>;
    std::priority_queue<State, std::vector<State>, std::greater<State>> todo;
    distance[source] = 0;
    todo.push({0, source});
    while (!todo.empty()) {
        const auto [du, u] = todo.top();
        todo.pop();
        if (du != distance[u]) continue;
        for (const auto& [v, w] : graph[u]) {
            if (w >= INF - du) continue;  // avoid overflow and reserve INF
            const i64 candidate = du + w;
            if (candidate >= distance[v]) continue;
            distance[v] = candidate;
            todo.push({candidate, v});
        }
    }
    return distance;
}

// Disjoint-set union: path compression + union by size.
// O(alpha(N)) amortized per operation; O(N) storage.
class DisjointSet {
    std::vector<int> parent_, size_;
    int components_;

    static int checked_size(int n) {
        if (n < 0) throw std::invalid_argument("negative size");
        return n;
    }

public:
    explicit DisjointSet(int n)
        : parent_(checked_size(n)), size_(n, 1), components_(n) {
        std::iota(parent_.begin(), parent_.end(), 0);
    }

    int find(int x) {
        check_vertex(x, static_cast<int>(parent_.size()));
        while (parent_[x] != x) {
            parent_[x] = parent_[parent_[x]];
            x = parent_[x];
        }
        return x;
    }

    bool unite(int a, int b) {
        a = find(a); b = find(b);
        if (a == b) return false;
        if (size_[a] < size_[b]) std::swap(a, b);
        parent_[b] = a;
        size_[a] += size_[b];
        --components_;
        return true;
    }

    bool same(int a, int b) { return find(a) == find(b); }
    int size(int x) { return size_[find(x)]; }
    int components() const { return components_; }
};

// O(V+E) time, O(V) extra space. Empty order for a cyclic graph.
// An empty graph also has an empty (valid) order.
inline std::vector<int> topological_sort(const Graph& graph) {
    const int n = static_cast<int>(graph.size());
    std::vector<std::size_t> indegree(n, 0);
    for (const auto& edges : graph)
        for (int v : edges) {
            check_vertex(v, n);
            ++indegree[v];
        }
    std::queue<int> todo;
    for (int u = 0; u < n; ++u)
        if (indegree[u] == 0) todo.push(u);
    std::vector<int> order;
    order.reserve(n);
    while (!todo.empty()) {
        const int u = todo.front();
        todo.pop();
        order.push_back(u);
        for (int v : graph[u])
            if (--indegree[v] == 0) todo.push(v);
    }
    if (order.size() != graph.size()) return {};
    return order;
}

// First index i in [0,n) with predicate(i) == true, or n if none.
// Predicate must switch monotonically from false to true. O(log(n+1)) calls.
template <typename Predicate>
int first_true(int n, Predicate predicate) {
    if (n < 0) throw std::invalid_argument("negative size");
    int lo = 0, hi = n;
    while (lo < hi) {
        const int mid = lo + (hi - lo) / 2;
        if (predicate(mid)) hi = mid;
        else lo = mid + 1;
    }
    return lo;
}
}  // namespace cp
#endif
