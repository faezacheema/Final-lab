#include <algorithm>
#include <functional>
#include <iostream>
#include <numeric>
#include <queue>
#include <set>
#include <tuple>
#include <vector>
using namespace std;

struct Edge { int u, v, w; };

// Prim: grow one tree from vertex 0, always taking the cheapest edge leaving it
vector<Edge> prim(int n, const vector<vector<pair<int, int>>>& adj) {
    vector<Edge> mst;
    vector<bool> inTree(n, false);
    priority_queue<tuple<int, int, int>, vector<tuple<int, int, int>>,
        greater<tuple<int, int, int>>> pq;   // (weight, from, to)
    pq.push({ 0, -1, 0 });
    while (!pq.empty()) {
        auto [w, from, u] = pq.top();
        pq.pop();
        if (inTree[u]) continue;
        inTree[u] = true;
        if (from != -1) mst.push_back({ from, u, w });
        for (auto [v, wt] : adj[u])
            if (!inTree[v]) pq.push({ wt, u, v });
    }
    return mst;
}

// Disjoint Set Union, used by Kruskal to detect cycles
int findRoot(vector<int>& parent, int x) {
    if (parent[x] != x) parent[x] = findRoot(parent, parent[x]);
    return parent[x];
}

// Kruskal: take edges from cheapest to costliest, skipping any that form a cycle
vector<Edge> kruskal(int n, vector<Edge> edges) {
    stable_sort(edges.begin(), edges.end(),
        [](const Edge& a, const Edge& b) { return a.w < b.w; });
    vector<int> parent(n);
    iota(parent.begin(), parent.end(), 0);
    vector<Edge> mst;
    for (const Edge& e : edges) {
        int a = findRoot(parent, e.u), b = findRoot(parent, e.v);
        if (a != b) {
            parent[a] = b;
            mst.push_back(e);
        }
    }
    return mst;
}

long long printMST(const string& name, const vector<Edge>& mst) {
    long long total = 0;
    cout << "\n" << name << " MST edges:\n";
    for (const Edge& e : mst) {
        cout << "  " << e.u << " - " << e.v << "  (weight " << e.w << ")\n";
        total += e.w;
    }
    cout << "Total cost: " << total << "\n";
    return total;
}

set<tuple<int, int, int>> asSet(const vector<Edge>& mst) {
    set<tuple<int, int, int>> s;
    for (const Edge& e : mst) s.insert({ min(e.u, e.v), max(e.u, e.v), e.w });
    return s;                              // direction of an edge does not matter
}

int main() {
    int n, m;
    cout << "Enter vertices and edges, then each edge as: u v w\n";
    if (!(cin >> n >> m) || n <= 0 || m < 0) { cout << "Invalid input\n"; return 1; }

    vector<vector<pair<int, int>>> adj(n);
    vector<Edge> edges;
    for (int i = 0; i < m; i++) {
        int u, v, w;
        if (!(cin >> u >> v >> w) || u < 0 || v < 0 || u >= n || v >= n) {
            cout << "Invalid edge\n";
            return 1;
        }
        adj[u].push_back({ v, w });
        adj[v].push_back({ u, w });
        edges.push_back({ u, v, w });
    }

    vector<Edge> p = prim(n, adj), k = kruskal(n, edges);
    if ((int)p.size() != n - 1) { cout << "Graph is not connected\n"; return 1; }

    long long pc = printMST("Prim's", p);
    long long kc = printMST("Kruskal's", k);

    cout << "\nComparison:\n";
    cout << "  Same total cost: " << (pc == kc ? "Yes" : "No") << "\n";
    cout << "  Identical edge sets: " << (asSet(p) == asSet(k) ? "Yes" : "No") << "\n";
}
