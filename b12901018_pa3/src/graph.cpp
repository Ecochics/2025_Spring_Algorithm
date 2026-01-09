// graph.cpp
#include "graph.h"
#include "types.h" // added
#include "grid.h" // added
#include <functional>
#include <queue>
#include <stdexcept>
#include <climits>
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
    int target,
    const std::vector<int> &vertexCost,
    std::vector<int> *outPrev
) {
    const int n = g.numVertices();
    std::vector<int> dist(n, INF);
    std::vector<int> prev(n, -1);

    // Estimate minimum possible edge cost (safe lower bound)
    int minEdgeCost = INT_MAX;
    for (int u = 0; u < n; ++u) {
        for (const auto &e : g.adj(u)) {
            minEdgeCost = std::min(minEdgeCost, e.baseCost);
        }
    }
    if (minEdgeCost == INT_MAX)
        minEdgeCost = 0;

    auto heuristic = [&](int v) -> int {
        // Safe admissible heuristic
        return (v == target ? 0 : minEdgeCost);
    };

    using PII = std::pair<int, int>; // (f = g + h, vertex)
    std::priority_queue<PII, std::vector<PII>, std::greater<PII>> pq;

    dist[source] = 0;
    pq.emplace(heuristic(source), source);

    while (!pq.empty()) {
        auto [f, u] = pq.top();
        pq.pop();

        if (u == target)
            break;

        int g_u = dist[u];

        for (const auto &e : g.adj(u)) {
            int v = e.to;
            int w = e.baseCost;

            int g_new = g_u + w + vertexCost[v];

            if (g_new < dist[v]) {
                dist[v] = g_new;
                prev[v] = u;

                int f_new = g_new + heuristic(v);
                pq.emplace(f_new, v);
            }
        }
    }

    if (outPrev)
        *outPrev = std::move(prev);

    return dist;
}
