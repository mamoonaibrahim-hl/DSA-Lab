//Task 1: Graph construction, BFS, DFS and cycle detection
#include <iostream>
#include <vector>
#include <queue>
#include <cstdlib>
using namespace std;

// Reads a whole number between low and high (asks again if it is wrong)
int readNumber(int low, int high)
{
    int value;
    while (true)
    {
        if (cin >> value)
        {
            if (value >= low && value <= high)
                return value;
        }
        else
        {
            if (cin.eof())          // no more input, so stop the program
                exit(1);
            cin.clear();            // remove the error state
            cin.ignore(1000, '\n'); // throw away the bad input
        }
        cout << "Invalid. Enter a number from " << low << " to " << high << ": ";
    }
}

// Checks if the edge u-v is already in the graph
bool edgeExists(const vector<vector<int> > &adj, int u, int v)
{
    for (int i = 0; i < (int)adj[u].size(); i++)
    {
        if (adj[u][i] == v)
            return true;
    }
    return false;
}

// Prints every vertex with its neighbours
void displayList(const vector<vector<int> > &adj)
{
    cout << "\nAdjacency List:\n";
    for (int i = 0; i < (int)adj.size(); i++)
    {
        cout << i << " -> ";
        for (int j = 0; j < (int)adj[i].size(); j++)
            cout << adj[i][j] << " ";
        cout << endl;
    }
}

// Breadth-First Search: visits the graph level by level using a queue
void BFS(const vector<vector<int> > &adj, int start)
{
    vector<bool> visited(adj.size(), false);
    queue<int> q;

    visited[start] = true;
    q.push(start);

    while (!q.empty())
    {
        int current = q.front();
        q.pop();
        cout << current << " ";

        for (int i = 0; i < (int)adj[current].size(); i++)
        {
            int next = adj[current][i];
            if (!visited[next])
            {
                visited[next] = true; // mark now so it is not added twice
                q.push(next);
            }
        }
    }
    cout << endl;
}

// Depth-First Search: goes as deep as possible, then comes back.
// parent is the vertex we came from. Returns true if a cycle is found.
bool DFS(const vector<vector<int> > &adj, int current, int parent,
         vector<bool> &visited, bool print)
{
    visited[current] = true;
    if (print)
        cout << current << " ";

    bool cycle = false;

    for (int i = 0; i < (int)adj[current].size(); i++)
    {
        int next = adj[current][i];
        if (!visited[next])
        {
            if (DFS(adj, next, current, visited, print))
                cycle = true;
        }
        else if (next != parent)
        {
            cycle = true; // visited before and not our parent
        }
    }
    return cycle;
}

// Runs DFS on every component, so no cycle is missed
bool hasCycle(const vector<vector<int> > &adj)
{
    vector<bool> visited(adj.size(), false);

    for (int i = 0; i < (int)adj.size(); i++)
    {
        if (!visited[i])
        {
            if (DFS(adj, i, -1, visited, false))
                return true;
        }
    }
    return false;
}

int main()
{
    cout << "Enter number of vertices (1 to 1000): ";
    int n = readNumber(1, 1000);

    int maxEdges = n * (n - 1) / 2;
    cout << "Enter number of edges (0 to " << maxEdges << "): ";
    int e = readNumber(0, maxEdges);

    vector<vector<int> > adj(n);

    if (e > 0)
        cout << "Enter each edge as: u v\n";

    int count = 0;
    while (count < e)
    {
        cout << "Edge " << count + 1 << ": ";
        int u = readNumber(0, n - 1);
        int v = readNumber(0, n - 1);

        if (u == v)
            cout << "Self loop is not allowed. Try again.\n";
        else if (edgeExists(adj, u, v))
            cout << "Edge already added. Try again.\n";
        else
        {
            adj[u].push_back(v); // undirected graph,
            adj[v].push_back(u); // so add both directions
            count++;
        }
    }

    displayList(adj);

    cout << "\nEnter starting vertex: ";
    int start = readNumber(0, n - 1);

    cout << "\nBFS Order: ";
    BFS(adj, start);

    cout << "DFS Order: ";
    vector<bool> visited(n, false);
    DFS(adj, start, -1, visited, true);
    cout << endl;

    if (hasCycle(adj))
        cout << "\nCycle Detected in Graph\n";
    else
        cout << "\nNo Cycle Found in Graph\n";

    return 0;
}