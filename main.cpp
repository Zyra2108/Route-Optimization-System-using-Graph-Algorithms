#include <bits/stdc++.h>
using namespace std;

class Graph {
public:
    unordered_map<string, vector<pair<string, int>>> edges;

    void add_edge(string u, string v, int w) {
        edges[u].push_back({v, w});
        edges[v].push_back({u, w});
    }
};

void dijkstra(Graph &graph, string start,
              unordered_map<string, int> &dist,
              unordered_map<string, string> &parent) {

    priority_queue<pair<int, string>,
                   vector<pair<int, string>>,
                   greater<pair<int, string>>> pq;

    pq.push({0, start});
    dist[start] = 0;
    parent[start] = "";

    while (!pq.empty()) {
        auto [cost, node] = pq.top();
        pq.pop();

        for (auto &edge : graph.edges[node]) {
            string neigh = edge.first;
            int w = edge.second;
            int new_cost = cost + w;

            if (!dist.count(neigh) || new_cost < dist[neigh]) {
                dist[neigh] = new_cost;
                parent[neigh] = node;
                pq.push({new_cost, neigh});
            }
        }
    }
}

vector<string> reconstruct_path(unordered_map<string, string> &parent, string end) {
    vector<string> path;
    while (end != "") {
        path.push_back(end);
        end = parent[end];
    }
    reverse(path.begin(), path.end());
    return path;
}

int main() {
    Graph graph;

    cout << "Enter node names (space separated): ";
    string line;
    getline(cin, line);
    stringstream ss(line);

    vector<string> nodes;
    unordered_set<string> nodeSet;
    string node;
    while (ss >> node) {
        nodes.push_back(node);
        nodeSet.insert(node);
    }

    if (nodes.size() < 2) {
        cout << "At least two nodes required.\n";
        return 0;
    }

    int e;
    cout << "Enter number of routes: ";
    cin >> e;

    cout << "Enter routes: <from> <to> <distance>\n";
    for (int i = 0; i < e; i++) {
        string u, v;
        int w;
        cin >> u >> v >> w;
        if (nodeSet.count(u) && nodeSet.count(v)) {
            graph.add_edge(u, v, w);
        } else {
            cout << "Invalid edge input. Skipping.\n";
        }
    }

    string start, end;
    cout << "Start node: ";
    cin >> start;
    cout << "Destination node: ";
    cin >> end;

    if (!nodeSet.count(start) || !nodeSet.count(end)) {
        cout << "Invalid start or destination.\n";
        return 0;
    }

    unordered_map<string, int> dist;
    unordered_map<string, string> parent;

    dijkstra(graph, start, dist, parent);

    if (!dist.count(end)) {
        cout << "No route found.\n";
        return 0;
    }

    cout << "\nShortest distance: " << dist[end] << endl;
    vector<string> path = reconstruct_path(parent, end);

    cout << "Path: ";
    for (int i = 0; i < path.size(); i++) {
        cout << path[i];
        if (i + 1 < path.size()) cout << " -> ";
    }
    cout << endl;

    return 0;
}
