#include "algorithms.hpp"
#include <cassert>
#include <iostream>
#include <random>

using namespace cp;

int main() {
    int cases = 0;
    auto check = [&](bool condition) {
        if (!condition) throw std::runtime_error("test #" + std::to_string(cases + 1) + " failed");
        ++cases;
    };

    check(bfs({{1, 2}, {3}, {}, {}, {}}, 0) == std::vector<int>({0,1,1,2,-1}));
    check(bfs({{}}, 0) == std::vector<int>({0}));
    WeightedGraph g = {{{1, 9}, {2, 2}}, {{3, 1}}, {{1, 3}}, {}, {}};
    check(dijkstra(g, 0) == std::vector<i64>({0,5,2,6,INF}));
    check(dijkstra({{{1, INF - 1}}, {{2, 3}}, {}}, 0)[2] == INF);
    try { dijkstra({{{0, -1}}}, 0); check(false); }
    catch (const std::invalid_argument&) { check(true); }

    DisjointSet d(5);
    check(d.unite(0,1)); check(d.unite(1,2));
    check(!d.unite(0,2)); check(d.size(1)==3);
    check(d.components()==3); check(!d.same(2,4));

    check(topological_sort({{1}, {0}}).empty());
    check(topological_sort({{1}, {2}, {}}) == std::vector<int>({0,1,2}));
    check(topological_sort({}).empty());
    check(first_true(0, [](int){ return true; }) == 0);

    std::mt19937 rng(20261217);
    // Verify BFS and Dijkstra against independent Floyd-Warshall on small graphs.
    for (int trial=0; trial<250; ++trial) {
        int n=1+rng()%12;
        Graph unweighted(n);
        WeightedGraph weighted(n);
        std::vector<std::vector<i64>> fw(n,std::vector<i64>(n,INF));
        std::vector<std::vector<int>> fu(n,std::vector<int>(n,10000));
        for (int u=0;u<n;++u) {
            fw[u][u]=fu[u][u]=0;
            for (int v=0;v<n;++v) if (u!=v && rng()%3==0) {
                int w=rng()%31;
                unweighted[u].push_back(v);
                weighted[u].push_back({v,w});
                fw[u][v]=w; fu[u][v]=1;
            }
        }
        for (int k=0;k<n;++k)
            for (int i=0;i<n;++i)
                for (int j=0;j<n;++j) {
                    if (fw[i][k]!=INF && fw[k][j]!=INF)
                        fw[i][j]=std::min(fw[i][j],fw[i][k]+fw[k][j]);
                    fu[i][j]=std::min(fu[i][j],fu[i][k]+fu[k][j]);
                }
        for (int s=0;s<n;++s) {
            check(dijkstra(weighted,s)==fw[s]);
            auto got=bfs(unweighted,s);
            for (int v=0;v<n;++v) check(got[v]==(fu[s][v]==10000?-1:fu[s][v]));
        }
        // DAG ordering: each edge must be directed from an earlier to a later position.
        Graph dag(n);
        for (int i=0;i<n;++i)
            for(int j=i+1;j<n;++j)
                if(rng()%3==0) dag[i].push_back(j);
        auto order=topological_sort(dag);
        check(order.size()==dag.size());
        std::vector<int> pos(n,-1);
        for(int i=0;i<n;++i) { check(pos[order[i]]==-1); pos[order[i]]=i; }
        for(int i=0;i<n;++i) for(int j:dag[i]) check(pos[i]<pos[j]);

        // DSU vs a simple component-label oracle.
        DisjointSet ds(n);
        std::vector<int> label(n);
        std::iota(label.begin(), label.end(), 0);
        for (int step=0;step<25;++step) {
            int a=rng()%n,b=rng()%n;
            int old=label[b], replacement=label[a];
            check(ds.unite(a,b)==(old!=replacement));
            for(int& k:label) if(k==old) k=replacement;
            for(int i=0;i<n;++i) {
                check(ds.same(a,i)==(label[a]==label[i]));
                check(ds.size(i)==std::count(label.begin(),label.end(),label[i]));
            }
            auto distinct=label;
            std::sort(distinct.begin(),distinct.end());
            check(ds.components()==std::unique(distinct.begin(),distinct.end())-distinct.begin());
        }
        for(int threshold=0;threshold<=n;++threshold)
            check(first_true(n,[=](int i){return i>=threshold;})==threshold);
    }
    std::cout << "PASS: " << cases << " deterministic checks\n";
}
