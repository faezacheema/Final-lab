#include <algorithm>
#include <climits>
#include <functional>
#include <iostream>
#include <queue>
#include <vector>
using namespace std;

int main() {
    int V, E;
    cout << "Enter V E, then roads (u v time), then source destination,\n"
        << "then optionally a blocked road (u v). Press Ctrl+D to finish.\n";
    if (!(cin >> V >> E) || V <= 0 || E < 0) { cout << "Invalid input\n"; return 1; }

    vector<vector<pair<int, int>>> adj(V);
    for (int i = 0; i < E; i++) {
        int u, v, w;
        if (!(cin >> u >> v >> w) || u < 0 || v < 0 || u >= V || v >= V || w < 0) {
            cout << "Invalid road\n";
            return 1;
        }
        adj[u].push_back({ v, w });
        adj[v].push_back({ u, w });
    }

    int src, dest;
    if (!(cin >> src >> dest) || src < 0 || dest < 0 || src >= V || dest >= V) {
        cout << "Invalid source or destination\n";
        return 1;
    }

    int bu = -1, bv = -1;                  // bonus: blocked road, if given
    if (!(cin >> bu >> bv)) bu = bv = -1;

    vector<long long> dist(V, LLONG_MAX);
    vector<int> parent(V, -1);
    priority_queue<pair<long long, int>, vector<pair<long long, int>>,
        greater<pair<long long, int>>> pq;   // (time, node)
    dist[src] = 0;
    pq.push({ 0, src });

    while (!pq.empty()) {
        auto [d, u] = pq.top();
        pq.pop();
        if (d > dist[u]) continue;         // outdated entry
        if (u == dest) break;              // shortest time to destination is final

        for (auto [v, w] : adj[u]) {
            if ((u == bu && v == bv) || (u == bv && v == bu)) continue;
            if (dist[u] + w < dist[v]) {
                dist[v] = dist[u] + w;
                parent[v] = u;
                pq.push({ dist[v], v });
            }
        }
    }

    if (dist[dest] == LLONG_MAX) {
        cout << "No route available\n";
        return 0;
    }

    vector<int> route;
    for (int x = dest; x != -1; x = parent[x]) route.push_back(x);
    reverse(route.begin(), route.end());

    cout << "Shortest Travel Time: " << dist[dest] << " minutes\nRoute: ";
    for (size_t i = 0; i < route.size(); i++)
        cout << (i ? " -> " : "") << route[i];
    cout << "\n";
}
