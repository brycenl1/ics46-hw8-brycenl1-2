#include "graph.h"

void run_graph(string label, string filename) {
    cout << label << ":" << endl;
    Graph G;
    file_to_graph(filename, G);

    cout << "MST: ";
    EdgeList mst = Kruskals(G);
    cout << mst << endl;
    cout << "Total weight = " << sum_weights(mst) << endl;

    cout << "DFS traversal: ";
    cout << dfs(G, 0) << endl;

    cout << "BFS traversal: ";
    cout << bfs(G, 0) << endl;
    cout << endl;
}

int main(int argc, char *argv[]) {
    if (argc > 1) {
        // Run single file from command line arg
        Graph G;
        file_to_graph(argv[1], G);
        cout << "MST: ";
        EdgeList mst = Kruskals(G);
        cout << mst << endl;
        cout << "Total weight = " << sum_weights(mst) << endl;
        cout << "DFS traversal: ";
        cout << dfs(G, 0) << endl;
        cout << "BFS traversal: ";
        cout << bfs(G, 0) << endl;
    } else {
        // Run all three test files
        run_graph("SMALL", "src/small.txt");
        run_graph("MEDIUM", "src/medium.txt");
        run_graph("LARGE", "src/large.txt");
    }
}
