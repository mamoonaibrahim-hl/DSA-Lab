// Task 1: Minimum Spanning Tree using Prim's and Kruskal's algorithms
#include <iostream>
#include <string>
#include <vector>
#include <queue>
#include <algorithm>
#include <functional>
using namespace std;

struct Edge {
    int u, v, w;   // road between u and v with weight w
};

// ---------- PRIM ----------
// Start at vertex 0 and keep adding the cheapest edge that reaches a new vertex.
vector<Edge> prim(const vector<vector<pair<int, int>>>& adj) {
    int n = adj.size();
    vector<bool> visited(n, false);
    vector<Edge> mst;

    // Each heap item is {weight, {to, from}}. The smallest weight is on top.
    typedef pair<int, pair<int, int>> Item;
    priority_queue<Item, vector<Item>, greater<Item>> pq;
    pq.push({0, {0, -1}});              // vertex 0 has no parent

    while (!pq.empty()) {
        int w = pq.top().first;
        int v = pq.top().second.first;
        int from = pq.top().second.second;
        pq.pop();

        if (visited[v]) continue;       // already in the tree, would make a cycle
        visited[v] = true;
        if (from != -1) mst.push_back({from, v, w});

        for (auto next : adj[v])
            if (!visited[next.first])
                pq.push({next.second, {next.first, v}});
    }
    return mst;
}

// ---------- KRUSKAL ----------
// Disjoint Set (Union-Find): tells us if two vertices are already connected.
struct DisjointSet {
    vector<int> parent, size;

    DisjointSet(int n) : parent(n), size(n, 1) {
        for (int i = 0; i < n; i++) parent[i] = i;   // everyone is their own leader
    }

    int find(int x) {
        if (parent[x] != x)
            parent[x] = find(parent[x]);             // path compression
        return parent[x];
    }

    bool unite(int a, int b) {
        a = find(a);
        b = find(b);
        if (a == b) return false;                    // same group, would make a cycle
        if (size[a] < size[b]) swap(a, b);
        parent[b] = a;                               // small group joins big group
        size[a] += size[b];
        return true;
    }
};

bool lighter(const Edge& a, const Edge& b) { return a.w < b.w; }

// Sort all edges, then take each one that does not make a cycle.
vector<Edge> kruskal(int n, vector<Edge> edges) {
    stable_sort(edges.begin(), edges.end(), lighter);  // ties keep input order
    DisjointSet ds(n);
    vector<Edge> mst;
    for (const Edge& e : edges)
        if (ds.unite(e.u, e.v)) mst.push_back(e);
    return mst;
}

// ---------- HELPERS ----------
int totalCost(const vector<Edge>& mst) {
    int sum = 0;
    for (const Edge& e : mst) sum += e.w;
    return sum;
}

void printMST(const string& name, const vector<Edge>& mst) {
    cout << "\n" << name << " MST edges (in order chosen):\n";
    for (const Edge& e : mst)
        cout << "  " << e.u << " - " << e.v << "  weight " << e.w << "\n";
    cout << "Total cost: " << totalCost(mst) << "\n";
}

// Edge 2-1 is the same as 1-2, so put the smaller vertex first, then sort.
vector<vector<int>> normalize(const vector<Edge>& mst) {
    vector<vector<int>> result;
    for (const Edge& e : mst)
        result.push_back({min(e.u, e.v), max(e.u, e.v), e.w});
    sort(result.begin(), result.end());
    return result;
}

int main() {
    int n, m;
    cout << "Enter vertices and edges, then each edge as u v w:\n";
    if (!(cin >> n >> m) || n < 1 || m < 0) {
        cout << "Invalid input\n";
        return 1;
    }

    vector<vector<pair<int, int>>> adj(n);   // adj[u] holds {neighbour, weight}
    vector<Edge> edges;
    for (int i = 0; i < m; i++) {
        int u, v, w;
        if (!(cin >> u >> v >> w) || u < 0 || u >= n || v < 0 || v >= n) {
            cout << "Invalid edge\n";
            return 1;
        }
        adj[u].push_back({v, w});            // undirected, so store both ways
        adj[v].push_back({u, w});
        edges.push_back({u, v, w});
    }

    cout << "\nAdjacency list (neighbour, weight):\n";
    for (int u = 0; u < n; u++) {
        cout << "  " << u << ":";
        for (auto p : adj[u]) cout << " (" << p.first << ", " << p.second << ")";
        cout << "\n";
    }

    vector<Edge> p = prim(adj);
    if ((int)p.size() != n - 1) {            // a spanning tree needs n-1 edges
        cout << "\nGraph is not connected, so no MST exists\n";
        return 0;
    }
    vector<Edge> k = kruskal(n, edges);

    printMST("Prim's", p);
    printMST("Kruskal's", k);

    cout << "\nComparison:\n";
    cout << "  Same MST cost?  " << (totalCost(p) == totalCost(k) ? "Yes" : "No") << "\n";
    cout << "  Same edge set?  " << (normalize(p) == normalize(k) ? "Yes" : "No") << "\n";
    return 0;
}
