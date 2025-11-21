#ifndef TOPOLOGICAL_SORT_H
#define TOPOLOGICAL_SORT_H

#include <vector>
#include <queue>
#include <stdexcept>
#include "graph.h"

class TopologicalSort {
public:
    // Perform topological sort on G
    TopologicalSort(Graph G);

    // Return true if a valid ordering exists
    bool HasOrdering();

    // Return the ordering (throws if none exists)
    std::vector<int> GetOrdering();

private:
    // ---- Q2.1: Data Members ----
    std::vector<bool> visited;     // Tracks whether a vertex has been visited
    std::vector<int> indegree;     // In-degree for each vertex
    std::vector<int> ordering;     // Final topological order

    // ---- Q2.1: Helper Functions ----
    void SetVisited(int v);
    bool IsVisited(int v);
    void FillInDegree(Graph G);

    // ---- Q2.2: Topological Sort Algorithm ----
    std::vector<int> LinearOrdering(Graph G);
};

// ---------------------------------------------------------------------------
// Q2.3: Constructor
// ---------------------------------------------------------------------------
TopologicalSort::TopologicalSort(Graph G)
{
    int n = G.GetNumVertices();

    visited.assign(n, false);
    indegree.assign(n, 0);

    FillInDegree(G);

    ordering = LinearOrdering(G);
}

// ---------------------------------------------------------------------------
// Q2.3: Public Methods
// ---------------------------------------------------------------------------
bool TopologicalSort::HasOrdering() {
    return !ordering.empty();
}

std::vector<int> TopologicalSort::GetOrdering() {
    if (ordering.empty())
        throw std::runtime_error("Graph contains a cycle. No ordering exists.");
    return ordering;
}

// ---------------------------------------------------------------------------
// Q2.1: Helper Methods
// ---------------------------------------------------------------------------
void TopologicalSort::SetVisited(int v) {
    visited[v] = true;
}

bool TopologicalSort::IsVisited(int v) {
    return visited[v];
}

void TopologicalSort::FillInDegree(Graph G) {
    int n = G.GetNumVertices();

    // For every vertex, look at its adjacency list
    for (int v = 0; v < n; v++) {
        for (int w : G.GetAdj(v)) {
            indegree[w]++;    // incoming edge increments in-degree
        }
    }
}

// ---------------------------------------------------------------------------
// Q2.2: Topological Sort (Kahn’s Algorithm)
// ---------------------------------------------------------------------------
std::vector<int> TopologicalSort::LinearOrdering(Graph G)
{
    int n = G.GetNumVertices();
    std::queue<int> q;
    std::vector<int> result;

    // Push all vertices with in-degree 0
    for (int v = 0; v < n; v++) {
        if (indegree[v] == 0) {
            q.push(v);
            SetVisited(v);
        }
    }

    // BFS-like process
    while (!q.empty()) {
        int v = q.front();
        q.pop();
        result.push_back(v);

        // Decrease indegree of neighbors
        for (int w : G.GetAdj(v)) {
            indegree[w]--;
            if (indegree[w] == 0) {
                q.push(w);
                SetVisited(w);
            }
        }
    }

    // If cycle exists, result will NOT contain all vertices
    if (result.size() != n)
        return {};

    return result;
}

/*
Q2.4: Time Complexity
----------------------
This algorithm runs in:

    O(V + E)

because:
- Every vertex is processed once → O(V)
- Every edge is examined exactly once → O(E)
*/

#endif // TOPOLOGICAL_SORT_H
