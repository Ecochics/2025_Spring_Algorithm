// graph.cpp
#include "graph.h"
#include "types.h" // added
#include "grid.h" // added
#include <functional>
#include <queue>
#include <stdexcept>
#include <utility>

Graph::Graph() = default;

Graph::Graph(int numVertices) {
    resize(numVertices);
}

void Graph::resize(int numVertices) {
    adj_.assign(numVertices, {});
}

void Graph::addEdge(int u, int v, int baseCost) {
    // TODO: add edge (u, v) between GCell u and v with baseCosts to the graph (Copilot)

    if (u < 0 || u >= numVertices() || v < 0 || v >= numVertices()) {
        throw std::out_of_range("Vertex index out of range");
    }
    Edge edgeUV{v, baseCost};
    adj_[u].push_back(edgeUV);
}




std::vector<int> dijkstra(
    const Graph &g,
    int source,
    const std::vector<int> &vertexCost,
    std::vector<int> *outPrev
) {
    const int n = g.numVertices();
    std::vector<int> dist(n, INF);
    std::vector<int> prev(n, -1); // parent array

    // TODO: implement Dijkstra's algorithm to compute shortest paths from source (Copilot)
    
    using PII = std::pair<int, int>;   // (dist, vertex)
    std::priority_queue<PII, std::vector<PII>, std::greater<PII>> pq;

    dist[source] = 0;
    pq.emplace(0, source);

    while (!pq.empty()) {
        auto [d, u] = pq.top();
        pq.pop();

        // Ignore outdated entries
        if (d > dist[u])
            continue;

        // Relax edges
        for (const auto &e : g.adj(u)) {
            int v = e.to;
            int w = e.baseCost;

            int nd = dist[u] + w + vertexCost[v];

            if (nd < dist[v]) {
                dist[v] = nd;
                prev[v] = u;
                pq.emplace(nd, v);
            }
        }
    }

    // Output parent array if requested
    if (outPrev) {
        *outPrev = std::move(prev);
    }

    return dist;
}


/*
std::vector<int> dijkstra(
    const Graph &g,
    int source,
    const std::vector<int> &vertexCost,
    std::vector<int> *outPrev
) {
    const int n = g.numVertices();
    std::vector<int> dist(n, INF);   // g-cost (actual cost so far)
    std::vector<int> prev(n, -1);

    // -------- A* REQUIREMENT: get target from prev pointer trick -------
    // The caller MUST set prev[0] = target index BEFORE calling.
    // Otherwise, no A* heuristic is used.
    int target = -1;
    if (outPrev && !outPrev->empty()) {
        target = (*outPrev)[0];  // (hack pattern commonly used in PA3 templates)
    }
    // If target isn't provided, fall back to regular Dijkstra.
    bool useAStar = (target >= 0 && target < n);

    auto heuristic = [&](int u) -> int {
        if (!useAStar) return 0;
        Coord3D cu = g.fromIndex(u);
        Coord3D ct = g.fromIndex(target);

        // Manhattan distance in 3D grid
        int h =
            abs(cu.layer - ct.layer) +
            abs(cu.col   - ct.col)   +
            abs(cu.row   - ct.row);

        return h * 1;  // scale 1 = admissible
    };

    using PII = std::pair<int, int>;  // (f-score, vertex)
    std::priority_queue<PII, std::vector<PII>, std::greater<PII>> pq;

    dist[source] = 0;
    pq.emplace(heuristic(source), source);

    while (!pq.empty()) {
        auto [f_u, u] = pq.top();
        pq.pop();

        if (useAStar && u == target) {
            // Early exit: A* optimization
            break;
        }

        if (f_u - heuristic(u) > dist[u]) {
            continue; // outdated
        }

        for (const auto &e : g.adj(u)) {
            int v = e.to;
            int w = e.baseCost;

            int g_new = dist[u] + w + vertexCost[v];  // actual cost

            if (g_new < dist[v]) {
                dist[v] = g_new;
                prev[v] = u;

                int f_new = g_new + heuristic(v);
                pq.emplace(f_new, v);
            }
        }
    }

    if (outPrev) {
        *outPrev = prev;   // copy out parent array
    }

    return dist;
}

*/