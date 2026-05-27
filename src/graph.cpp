#include "graph.h"
#include <iostream>
#include <fstream>
#include <vector>
#include <algorithm>
#include <numeric>
#include <queue>
#include <stack>

using namespace std;

void error(string msg){
    cout << "ERROR: " << msg << endl;
}

DisjointSet::DisjointSet(int numVertices){
    subsets.resize(numVertices);
}

void DisjointSet::makeSet(Vertex x){
    subsets[x].parent = x;
}

Vertex DisjointSet::findSet(Vertex x){
    if (subsets[x].parent == x) return x;
    subsets[x].parent = findSet(subsets[x].parent);
    return subsets[x].parent;
}

void DisjointSet::unionSets(Vertex x, Vertex y){
    Vertex rootx = findSet(x);
    Vertex rooty = findSet(y);
    if (rootx != rooty) {
        subsets[rootx].parent = rooty; 
    }
}


EdgeList Kruskals(const Graph& G){
    DisjointSet ds(G.numVertices);
    for (int i = 0; i < G.numVertices; i++){
        ds.makeSet(i);
    }

    EdgeList el;
    Graph sortedGraph = G.sort_edges();

    for (Edge e: sortedGraph){
        if (ds.findSet(e.u) != ds.findSet(e.v)){
            ds.unionSets(e.u, e.v);
            el.push_back(e);
        }
    }
    return el;
}

int sum_weights(EdgeList const& L){
    int sum = 0;
    for (Edge e: L){
        sum += e.weight;
    }
    return sum;
}

void file_to_graph(string filename, Graph & G) {
    ifstream inFile(filename);
    if (!inFile) error("CAN NOT OPEN FILE: " + filename);
    inFile >> G;
    inFile.close();
}

Graph Graph::sort_edges() const {
    Graph sortedGraph = *this;
    std::sort(sortedGraph.begin(), sortedGraph.end(), [](const Edge& a, const Edge& b) {
        return a.weight < b.weight;
    });
    return sortedGraph;
}

VertexList Graph::edges_from(Vertex vertex) const {
    VertexList neighbors;
    for (const Edge& e : *this) {
        if (e.u == vertex) neighbors.push_back(e.v);
    }
    return neighbors;
}

VertexList bfs(const Graph& graph, Vertex startVertex){
    VertexList visited_order;
    vector<bool> visited(graph.numVertices, false);
    queue<Vertex> q;

    visited[startVertex] = true;
    q.push(startVertex);

    while (!q.empty()){
        Vertex v = q.front();
        q.pop();
        visited_order.push_back(v);
        VertexList neighbors = graph.edges_from(v); 
        for (Vertex w : neighbors){
            if (!visited[w]) {
                visited[w] = true;
                q.push(w);
            }
        }
    }
    return visited_order;
}

VertexList dfs(const Graph& graph, Vertex startVertex){
    VertexList visited_order;
    vector<bool> visited(graph.numVertices, false);
    stack<Vertex> s;

    s.push(startVertex);

    while (!s.empty()){
        Vertex v = s.top();
        s.pop();
        
        if (visited[v]) {
            continue;
        }
        visited[v] = true;
        visited_order.push_back(v);

        VertexList neighbors = graph.edges_from(v);
        
        for (Vertex w : neighbors){
            if (!visited[w]) {
                s.push(w);
            }
        }
    }
    return visited_order;
}

string get_arg(int argc, char *argv[], string def) {
    if (argc > 1) {
        return argv[1];
    }
    return def;
}