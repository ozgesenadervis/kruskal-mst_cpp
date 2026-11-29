#include <iostream>
#include <algorithm>
#include <vector>
#include <queue>
#include <tuple>
#include <functional>
#include <ctime>
#include <iomanip>
using namespace std;

struct Edge {
    int start;
    int end;
    int cost;
};

int find_rootNode(int x, vector<int>& rootOf) {
    if(rootOf[x] != x) {
        int r = find_rootNode(rootOf[x], rootOf);
        rootOf[x] = r;
    }
    return rootOf[x];
}

void combine_sets(int a, int b, vector<int>& rootOf, vector<int>& depth) {
    int ra = find_rootNode(a, rootOf);
    int rb = find_rootNode(b, rootOf);
    if(ra != rb) {
        if(depth[ra] < depth[rb]) {
            rootOf[ra] = rb;
        }
        else if(depth[ra] > depth[rb]) {
            rootOf[rb] = ra;
        }
        else {
            rootOf[rb] = ra;
            depth[ra]++;
        }
    }
}

int kruskalAlg(vector<Edge> edges, int nVertices) {
    int nEdges = edges.size();

    sort(edges.begin(), edges.end(),
         [](const Edge& a, const Edge& b) {
             return a.cost < b.cost;
         });

    vector<int> rootOf(nVertices);
    vector<int> depth(nVertices, 0);
    for(int i = 0; i < nVertices; i++) {
        rootOf[i] = i;
    }

    int totalCost = 0;
    int totalEdges = 0;
    int selectedEdges = 0;
    int rejectedEdges = 0;
    cout << "Edges for network at minimum cost:" << endl;
    cout << left << setw(25) << "Edges" << "Cost" << endl;

    for(int i = 0; i < nEdges; i++) {
        int u = edges[i].start;
        int v = edges[i].end;

        if(find_rootNode(u, rootOf) != find_rootNode(v, rootOf)) {
            cout << left << setw(25)
                 << ("[SELECTED] " + to_string(edges[i].start) + " - " + to_string(edges[i].end))
                 << edges[i].cost << endl;
            totalCost += edges[i].cost;
            combine_sets(u, v, rootOf, depth);
            totalEdges++;
            selectedEdges++;
        }
        else {
            cout << left << setw(25)
                 << ("[REJECTED] " + to_string(edges[i].start) + " - " + to_string(edges[i].end))
                 << edges[i].cost << " | Creates a cycle" << endl;
            rejectedEdges++;
        }
    }
    cout << endl;
    cout << "Kruskal's Algorithm:" << endl;
    cout << "Selected Edges: " << selectedEdges << endl;
    cout << "Rejected Edges: " << rejectedEdges << endl;

    if(totalEdges != nVertices - 1) {
        cout << "Graph is disconnected!" << endl;
        cout << "Minimum Spanning Tree cannot be created." << endl;
    }
    else {
        cout << "Total Minimum Cost: " << totalCost << endl;
    }

    cout << endl;
    cout << "Algorithm Analysis of Kruskal:" << endl;
    cout << "Number of Vertices: " << nVertices << endl;
    cout << "Number of Edges: " << nEdges << endl;
    cout << "Time Complexity: O(E log E)" << endl;
    cout << "Space Complexity: O(V + E)" << endl;

    if(totalEdges != nVertices - 1) {
        return -1;
    }
    return totalCost;
}

int primAlg(vector<Edge>& edges, int nVertices) {
    vector<vector<pair<int, int>>> adj(nVertices);

    for(const Edge& e : edges) {
        adj[e.start].push_back({e.end, e.cost});
        adj[e.end].push_back({e.start, e.cost});
    }
    vector<bool> visited(nVertices, false);

    priority_queue<
            tuple<int, int, int>,
            vector<tuple<int, int, int>>,
            greater<tuple<int, int, int>>
    > pq;

    pq.push({0, 0, -1});
    int totalCost = 0;
    int totalEdges = 0;
    cout << endl;
    cout << "Prim's Algorithm:" << endl;
    cout << "Selected Edges:" << endl;

    while(!pq.empty()) {
        tuple<int, int, int> current = pq.top();
        pq.pop();
        int cost = get<0>(current);
        int node = get<1>(current);
        int parent = get<2>(current);
        if(visited[node]) {
            continue;
        }
        visited[node] = true;
        if(parent != -1) {
            cout << parent << " - " << node << " | Cost: " << cost << endl;
            totalCost += cost;
            totalEdges++;
        }

        for(pair<int, int> neighbor : adj[node]) {
            int nextNode = neighbor.first;
            int edgeCost = neighbor.second;
            if(!visited[nextNode]) {
                pq.push({edgeCost, nextNode, node});
            }
        }
    }

    if(totalEdges != nVertices - 1) {
        cout << "Graph is disconnected!" << endl;
        cout << "Minimum Spanning Tree cannot be created." << endl;
    }
    else {
        cout << "Total Minimum Cost: " << totalCost << endl;
    }

    cout << endl;
    cout << "Algorithm Analysis of Prim:" << endl;
    cout << "Number of Vertices: " << nVertices << endl;
    cout << "Number of Edges: " << edges.size() << endl;
    cout << "Time Complexity: O(E log V)" << endl;
    cout << "Space Complexity: O(V + E)" << endl;

    if(totalEdges != nVertices - 1) {
        return -1;
    }
    return totalCost;
}

int main() {
    int nVertices, nEdges;
    vector<Edge> edges;
    cout << "Enter the number of nodes (V): ";
    cin >> nVertices;
    if(cin.fail()) {
        cout << "Invalid input!" << endl;
        return 1;
    }

    if(nVertices <= 0) {
        cout << "Invalid number of nodes!" << endl;
        return 1;
    }
    cout << "Enter the number of edges (E): ";
    cin >> nEdges;
    if(cin.fail()) {
        cout << "Invalid input!" << endl;
        return 1;
    }

    if(nEdges < 0) {
        cout << "Invalid number of edges!" << endl;
        return 1;
    }

    for(int i = 0; i < nEdges; i++) {
        Edge e;
        cout << "Enter edge " << i + 1 << " (start - end - cost): ";
        cin >> e.start >> e.end >> e.cost;
        if(cin.fail()) {
            cout << "Invalid edge input!" << endl;
            return 1;
        }
        if(e.start < 0 || e.start >= nVertices || e.end < 0 || e.end >= nVertices) {
            cout << "Invalid node number!" << endl;
            return 1;
        }
        if(e.start == e.end) {
            cout << "A node cannot connect to itself!" << endl;
            return 1;
        }
        edges.push_back(e);
    }

    clock_t startKruskal = clock();
    int kruskalCost = kruskalAlg(edges, nVertices);
    clock_t endKruskal = clock();
    double kruskalTime = double(endKruskal - startKruskal) / CLOCKS_PER_SEC;

    clock_t startPrim = clock();
    int primCost = primAlg(edges, nVertices);
    clock_t endPrim = clock();
    double primTime = double(endPrim - startPrim) / CLOCKS_PER_SEC;

    cout << endl;
    cout << "Performance Comparison:" << endl;
    cout << "Kruskal Execution Time: " << kruskalTime << " seconds" << endl;
    cout << "Prim Execution Time: " << primTime << " seconds" << endl;
    cout << endl;
    cout << "Algorithm Result Comparison:" << endl;

    if(kruskalCost == -1 || primCost == -1) {
        cout << "Comparison cannot be completed." << endl;
    }
    else if(kruskalCost == primCost) {
        cout << "Both algorithms produced the same MST cost." << endl;
        cout << "Minimum Cost: " << kruskalCost << endl;
    }
    else {
        cout << "Warning: MST costs are different!" << endl;
    }
    return 0;
}
