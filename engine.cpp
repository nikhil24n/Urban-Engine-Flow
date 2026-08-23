#include <bits/stdc++.h>
#include "json.hpp"
using json = nlohmann::json;
using namespace std;

// `rev` is the index, within the OTHER node's adjacency list, of
// this edge's paired reverse edge. This is what lets the flow
// algorithms "undo" flow they've pushed — a core idea in residual
// graphs. It is set up for you in buildGraph() below; you don't
// need to build this wiring yourself, just understand that it
// exists and how to use it (you'll need g.adj[u.to][u.rev] inside
// your flow algorithms).
struct Edge {
    int to;
    double weight;
    long long cap;
    long long flow = 0;
    int rev = -1;
};

struct Graph {
    int n;
    vector<vector<Edge>> adj;
    Graph(int vertices) : n(vertices), adj(vertices) {}
    void addEdge(int from, int to, double w, long long cap) {
    Edge a = {to, w, cap, 0, (int)adj[to].size()};
    // CHANGE THIS LINE: Set the reverse weight to 1e18 (infinity)
    Edge b = {from, 1e18, 0,  0, (int)adj[from].size()}; 

    adj[from].push_back(a);
    adj[to].push_back(b);
}
};

Graph buildGraphForDijkstra(const json& input) {
    int n = input.at("num_nodes").get<int>();
    Graph g(n);

    for (auto &e : input.at("edges")) {
        int u = e.at("from").get<int>();
        int v = e.at("to").get<int>();
        double w = e.value("weight", 1.0);

        g.addEdge(u, v, w, 0);

        if (e.value("undirected", false))
            g.addEdge(v, u, w, 0);
    }

    return g;
}

Graph buildGraph(const json& input) {
    int n = input.at("num_nodes").get<int>();
    Graph g(n);
    for (auto& e : input.at("edges")) {
        int u = e.at("from").get<int>();
        int v = e.at("to").get<int>();
        double w = e.value("weight", 1.0);
        long long cap = e.value("capacity", 0LL);
        g.addEdge(u, v, w, cap);
        if (e.value("undirected", false)) {
            g.addEdge(v, u, w, cap);
        }
    }
    return g;
}

json runDijkstra(const Graph& g, int source, int target) {
    json result;
    //
    vector<double> dist(g.n, 1e18);
    vector<int> parent(g.n, -1);

    priority_queue<
        pair<double,int>,
        vector<pair<double,int>>,
        greater<pair<double,int>>
    > pq;

    dist[source] = 0;
    pq.push({0, source});

    while(!pq.empty()){

        auto cur = pq.top();
        pq.pop();

        double d = cur.first;
        int node = cur.second;

        if(d > dist[node]) continue;

        for(const Edge &e : g.adj[node]){

            if(dist[e.to] > dist[node] + e.weight){

                dist[e.to] = dist[node] + e.weight;
                parent[e.to] = node;

                pq.push({dist[e.to], e.to});
            }
        }
    }

    if(dist[target] == 1e18){
        result["found"] = false;
        return result;
    }

    vector<int> path;

    for(int v = target; v != -1; v = parent[v])
        path.push_back(v);

    reverse(path.begin(), path.end());

    result["found"] = true;
    result["distance"] = dist[target];
    result["path"] = path;
    return result;
}

bool bfs(const Graph& g, int source, int target, vector<int>& level) {
    fill(level.begin(), level.end(), -1);
    level[source] = 0;
    queue<int> q;
    q.push(source);
    
    while (!q.empty()) {
        int u = q.front();
        q.pop();
        
        for (const auto& edge : g.adj[u]) {
            if (edge.cap - edge.flow > 0 && level[edge.to] == -1) {
                level[edge.to] = level[u] + 1;
                q.push(edge.to);
            }
        }
    }
    return level[target] != -1;
}

long long dfs(Graph& g, int u, int target, long long pushed, vector<int>& ptr, const vector<int>& level) {
    if (pushed == 0) return 0;
    if (u == target) return pushed;
    
    for (int& cid = ptr[u]; cid < g.adj[u].size(); ++cid) {
        auto& edge = g.adj[u][cid];
        int tr = edge.to;
        
        if (level[u] + 1 != level[tr] || edge.cap - edge.flow == 0) continue;
        
        long long push = dfs(g, tr, target, min(pushed, edge.cap - edge.flow), ptr, level);
        if (push == 0) continue;
        
        edge.flow += push;
        g.adj[tr][edge.rev].flow -= push;
        return push;
    }
    return 0;
}

json runDinic(Graph& g, int source, int target) {
    json result;
    long long flow = 0;
    //algo here
    vector<int> level(g.n);

    while(bfs(g, source, target, level)){

        vector<int> ptr(g.n,0);

        while(long long pushed =
              dfs(g, source, target, LLONG_MAX, ptr, level))
        {
            flow += pushed;
        }
    }
    result["found"] = true;
    result["max_flow"] = flow;
    return result;
}

json runMinCut(Graph& g, int source, int target) {
    json result;
    result["found"] = true;
    
    return result;
}

// ==================================================================
// DISPATCH — given, you shouldn't need to modify this
// ==================================================================
int main() {
    ostringstream ss;
    ss << cin.rdbuf();
    string input_str = ss.str();

    json input;
    try {
        input = json::parse(input_str);
    } catch (const exception& ex) {
        json err;
        err["error"] = string("invalid JSON input: ") + ex.what();
        std::cout << err.dump() << std::endl;
        return 1;
    }

    string algorithm = input.value("algorithm", "");
    int source = input.value("source", 0);
    int target = input.value("target", 0);

    json result;
    try {
        if (algorithm == "dijkstra") {
            Graph g = buildGraphForDijkstra(input);
            result = runDijkstra(g, source, target);
        } else if (algorithm == "dinic") {
            Graph g = buildGraph(input);
            result = runDinic(g, source, target);
        } else if (algorithm == "min_cut") {
            Graph g = buildGraph(input);
            result = runMinCut(g, source, target);
        } else {
            result["error"] = "unknown algorithm: " + algorithm;
            result["algorithm"] = algorithm;
            std::cout << result.dump() << std::endl;
            return 1;
        }
    } catch (const exception& ex) {
        result = json{};
        result["error"] = string("runtime error: ") + ex.what();
        std::cout << result.dump() << std::endl;
        return 1;
    }

    result["algorithm"] = algorithm;
    std::cout << result.dump() << std::endl;
    return 0;
}