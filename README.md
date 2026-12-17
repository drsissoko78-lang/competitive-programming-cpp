# Competitive Programming — C++17

A compact educational collection of algorithms for competitive programming, with executable deterministic tests. Maintained on Abdoulaye Sissoko's GitHub profile; this first version was prepared with AI assistance. It is independent of past competition submissions and does not contain private contest bots or team code.

[Abdoulaye Sissoko — portfolio](https://drsissoko78-lang.github.io/) · [LinkedIn](https://www.linkedin.com/in/abdoulaye-sissoko-9ba63b456/)

## Algorithms

| Algorithm | Use case | Time complexity | Extra space |
|---|---|---|---|
| BFS | Shortest paths in unweighted graphs | O(V + E) | O(V) |
| Dijkstra | Nonnegative weighted shortest paths | O((V + E) log(max(2,E))) | O(V + E) |
| Union-find / DSU | Dynamic connectivity | O(α(N)) amortized per operation | O(N) |
| Topological sort | Dependency ordering, cycle detection | O(V + E) | O(V) |
| Binary search (first true) | Monotone feasibility queries | O(log(N + 1)) predicate calls | O(1) |

## Build and run the tests

Requires a C++17 compiler (GCC or Clang).

```bash
g++ -std=c++17 -O2 -Wall -Wextra -Wpedantic tests.cpp -o tests
./tests
```

Expected output:

```text
PASS: 122098 deterministic checks
```

The suite includes edge cases and 250 seeded random graph/DSU trials, comparing shortest paths with Floyd-Warshall and connectivity with a simple component-label oracle. Run it locally to reproduce the result; there is no claim of online judge acceptance.

## Example

```cpp
#include "algorithms.hpp"
#include <iostream>

int main() {
    cp::Graph g = {{1, 2}, {3}, {}, {}};
    auto d = cp::bfs(g, 0);
    std::cout << d[3] << '\n';  // 2

    cp::DisjointSet groups(4);
    groups.unite(0, 1);
    std::cout << groups.components() << '\n';  // 3
}
```

### Contracts and limitations

- Vertices are zero-indexed; supply valid indices and graphs that fit in an `int` vertex count.
- BFS returns `-1` for unreachable vertices.
- Dijkstra rejects negative weights; `cp::INF` denotes unreachable distances or lengths at/above the reserved 64-bit maximum.
- Topological sort returns an empty vector for a cycle (also valid for the empty graph).
- Binary search requires a false-to-true monotone predicate.
- Tests cover small random instances; they are not a performance benchmark or formal proof.

## Français

Ce dépôt est un premier support pédagogique en algorithmique et programmation compétitive. Les exemples sont génériques, documentés et testés de façon reproductible. Il est destiné à être enrichi progressivement par des exercices, des explications et des contributions personnelles. Il ne contient aucun code privé de compétition.
