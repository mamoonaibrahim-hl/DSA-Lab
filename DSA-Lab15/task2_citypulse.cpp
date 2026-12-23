// Task 2: CityPulse - Emergency Ambulance Dispatch (Dijkstra's algorithm)
#include <iostream>
#include <vector>
#include <queue>
#include <algorithm>
#include <functional>
#include <climits>
using namespace std;

// Fills dist[] and parent[]. Road (bu, bv) is blocked; use -1 -1 for none.
void dijkstra(const vector<vector<pair<int, int>>>& adj, int source,
              int bu, int bv, vector<int>& dist, vector<int>& parent) {
    // Heap item is {time, node}. The smallest time is on top.
    priority_queue<pair<int, int>, vector<pair<int, int>>, greater<pair<int, int>>> pq;
    dist[source] = 0;
    pq.push({0, source});

    while (!pq.empty()) {
        int d = pq.top().first;
        int u = pq.top().second;
        pq.pop();

        if (d > dist[u]) continue;           // old entry, a better one was used

        for (auto road : adj[u]) {
            int v = road.first;
            int w = road.second;

            // Bonus: skip the blocked road in both directions
            if ((u == bu && v == bv) || (u == bv && v == bu)) continue;

            if (dist[u] + w < dist[v]) {     // found a faster way to v
                dist[v] = dist[u] + w;
                parent[v] = u;               // remember who brought us here
                pq.push({dist[v], v});
            }
        }
    }
}

int main() {
    int V, E;
    cout << "Enter V and E, then each road as u v minutes, then source and destination:\n";
    if (!(cin >> V >> E) || V < 1 || E < 0) {
        cout << "Invalid input\n";
        return 1;
    }

    vector<vector<pair<int, int>>> adj(V);   // adj[u] holds {neighbour, minutes}
    for (int i = 0; i < E; i++) {
        int u, v, w;
        if (!(cin >> u >> v >> w) || u < 0 || u >= V || v < 0 || v >= V || w < 0) {
            cout << "Invalid road (Dijkstra needs times of 0 or more)\n";
            return 1;
        }
        adj[u].push_back({v, w});            // two-way road
        adj[v].push_back({u, w});
    }

    int source, destination;
    if (!(cin >> source >> destination) || source < 0 || source >= V ||
        destination < 0 || destination >= V) {
        cout << "Invalid source or destination\n";
        return 1;
    }

    int bu, bv;
    cout << "Enter blocked road u v (or -1 -1 for none):\n";
    if (!(cin >> bu >> bv)) bu = bv = -1;    // nothing entered means no blocked road

    vector<int> dist(V, INT_MAX), parent(V, -1);
    dijkstra(adj, source, bu, bv, dist, parent);

    if (dist[destination] == INT_MAX) {
        cout << "\nNo route available\n";
        return 0;
    }

    // Walk back from destination to source using parent[], then reverse
    vector<int> route;
    for (int node = destination; node != -1; node = parent[node])
        route.push_back(node);
    reverse(route.begin(), route.end());

    cout << "\nShortest Travel Time: " << dist[destination] << " minutes\n";
    cout << "Route: ";
    for (size_t i = 0; i < route.size(); i++) {
        if (i > 0) cout << " -> ";
        cout << route[i];
    }
    cout << "\n";
    return 0;
}
