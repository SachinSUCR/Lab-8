#ifndef GRAPH_H
#define GRAPH_H

#include <vector>
#include <iostream>
#include <sstream>

class Graph {
public:
    // Build graph from input file stream
    Graph(std::istream &in) {
        int n;
        in >> n;

        numVertices = n;
        adjList.assign(n, std::vector<int>());

        int u, v;
        while (in >> u >> v) {
            // Directed edge u -> v
            adjList[u].push_back(v);
        }
    }

    // Number of vertices
    int GetNumVertices() const {
        return numVertices;
    }

    // Adjacency list for vertex v
    const std::vector<int>& GetAdj(int v) const {
        return adjList[v];
    }

private:
    int numVertices;
    std::vector<std::vector<int>> adjList;
};

#endif // GRAPH_H
