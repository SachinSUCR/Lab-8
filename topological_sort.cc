#include <fstream>
#include <iostream>
#include "topological_sort.h"

int main(int argc, char *argv[]) {

    if (argc != 2) {
        std::cerr << "Usage: " << argv[0]
                  << " <graph.txt>" << std::endl;
        return 1;
    }

    std::ifstream ifs(argv[1]);
    if (!ifs) {
        std::cerr << "Error: cannot open file.\n";
        return 1;
    }

    Graph G(ifs);

    TopologicalSort topo(G);

    if (topo.HasOrdering()) {
        std::cout << "possible order: ";
        for (int v : topo.GetOrdering()) {
            std::cout << v << " ";
        }
        std::cout << std::endl;
    } else {
        std::cout << "No ordering found.\n";
    }

    return 0;
}
