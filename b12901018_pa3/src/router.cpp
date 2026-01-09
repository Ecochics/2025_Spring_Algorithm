// router.cpp
#include "router.h"
#include <algorithm>
#include <cctype>
#include <cmath>
#include <fstream>
#include <iostream>
#include <climits>
#include <chrono>

static std::vector<int> historyCost;
using Clock = std::chrono::steady_clock;
namespace {

constexpr int OVERFLOW_WEIGHT = 100000;

int totalVertices(const Grid &grid) {
    return grid.numLayers() * grid.xSize() * grid.ySize();
}

char normalizeDir(char d) {
    return static_cast<char>(std::toupper(static_cast<unsigned char>(d)));
}

std::vector<Coord3D> reconstructPath(
    const Grid &grid,
    int sourceIdx,
    int targetIdx,
    const std::vector<int> &prev
) {
    // TODO: Starting from targetIdx, follow the `prev` parent array (produced by
    // dijkstra) until you reach sourceIdx or hit -1. You should store each vertex
    // index you visit so you can reverse the order later. Use grid.fromIndex(idx)
    // to convert each flat index back to a Coord3D {layer, col, row}. The resulting
    // vector should go from the source coordinate to the target coordinate.
    // Return an empty vector if the target is unreachable (i.e., prev chain does
    // not lead back to the source).

    std::vector<int> chain;   // store indices in reverse order

    int cur = targetIdx;
    while (cur != -1) {
        chain.push_back(cur);
        if (cur == sourceIdx) break;
        cur = prev[cur];
    }

    // If we never reached the source → unreachable
    if (chain.back() != sourceIdx) {
        return {};
    }

    // Reverse to get source → target
    std::reverse(chain.begin(), chain.end());

    // Convert indices to 3D coordinates
    std::vector<Coord3D> path;
    path.reserve(chain.size());

    for (int idx : chain) {
        path.push_back(grid.fromIndex(idx));
    }

    return path;


    // return {};
}

std::vector<Coord3D> buildFallbackPath(const Grid &grid, const Net &net) {
    // TODO: Produce a deterministic Manhattan-style backup route when Dijkstra fails. 
    // Start from net.pin1 (source) and peek at grid.layerInfo(layer).direction to decide whether you need to swap layers
    // so that the preferred direction (H or V) matches the axis you are about to walk. 
    // Move one gcell at a time by incrementing/decrementing Coord3D::col for horizontal moves and Coord3D::row for vertical moves until you reach net.pin2.
    // Whenever you change layer, append the intermediate Coord3D so downstream code can emit via segments.
    // Return the ordered list of coordinates from source to target.
    std::vector<Coord3D> path;

    Coord3D cur = net.pin1;
    const Coord3D target = net.pin2;

    path.push_back(cur);

    // Helper lambda for recording layer changes (via)
    auto changeLayer = [&](int newLayer) {
        if (cur.layer != newLayer) {
            cur.layer = newLayer;
            path.push_back(cur);  // record via position
        }
    };

    // Determine preferred directions for each layer
    // 'H' = horizontal preferred → movement in col is preferred
    // 'V' = vertical preferred   → movement in row is preferred
    auto pref = [&](int layer) {
        return grid.layerInfo(layer).direction; // 'H' or 'V'
    };

    // 1) Move in X direction (cols) first
    if (cur.col != target.col) {
        // Pick layer whose preference is 'H'
        for (int l = 0; l < grid.numLayers(); l++) {
            if (pref(l) == 'H') {
                changeLayer(l);
                break;
            }
        }

        int step = (target.col > cur.col ? 1 : -1);
        while (cur.col != target.col) {
            cur.col += step;
            path.push_back(cur);
        }
    }

    // 2) Then move in Y direction (rows)
    if (cur.row != target.row) {
        // Pick layer whose preference is 'V'
        for (int l = 0; l < grid.numLayers(); l++) {
            if (pref(l) == 'V') {
                changeLayer(l);
                break;
            }
        }

        int step = (target.row > cur.row ? 1 : -1);
        while (cur.row != target.row) {
            cur.row += step;
            path.push_back(cur);
        }
    }

    // 3) Finally ensure correct ending layer (if needed)
    if (cur.layer != target.layer) {
        changeLayer(target.layer);
    }

    return path;


    // return {};
}

void updateDemandAlongPath(
    Grid &grid,
    int netId,
    const std::vector<Coord3D> &coords
) {
    for (const Coord3D &c : coords) {
        grid.addDemandForNetGCell(netId, c.layer, c.col, c.row);
    }
}

} // namespace

Graph buildGraphFromGrid(const Grid &grid) {
    Graph g(totalVertices(grid));

    // TODO: Build the routing graph by iterating over layers/rows/cols and calling
    // grid.gcellIndex(layer, col, row) to convert 3D coordinates into vertex ids.
    // Use grid.layerInfo(layer).direction to determine whether the preferred track direction is horizontal or vertical, 
    // and add edges with g.addEdge(u, v, cost) using the wire length returned by grid.horizontalDist(col) / grid.verticalDist(row).
    // Remember to add via edges between layers when grid.numLayers() > 1, using grid.wlViaCost() as the edge weight.
    const int L = grid.numLayers(); // L = 2
    const int R = grid.ySize();
    const int C = grid.xSize();


    for (int l = 0; l < L; l++) {
        char dir = grid.layerInfo(l).direction;   // 'H' or 'V'

        for (int r = 0; r < R; r++) {
            for (int c = 0; c < C; c++) {
                int u = grid.gcellIndex(l, c, r);

                // ------------------------
                // Horizontal edges (if H)
                // ------------------------
                if (dir == 'H') {
                    // c → c+1
                    if (c + 1 < C) {
                        int v = grid.gcellIndex(l, c + 1, r);
                        int cost = grid.horizontalDist(c);
                        g.addEdge(u, v, cost);
                        g.addEdge(v, u, cost);   // undirected
                    }
                }

                // ------------------------
                // Vertical edges (if V)
                // ------------------------
                if (dir == 'V') {
                    // r → r+1
                    if (r + 1 < R) {
                        int v = grid.gcellIndex(l, c, r + 1);
                        int cost = grid.verticalDist(r);
                        g.addEdge(u, v, cost);
                        g.addEdge(v, u, cost);   // undirected
                    }
                }

                // ------------------------
                // Via edges (always allowed)
                // ------------------------
                if (l + 1 < L) {
                    int v = grid.gcellIndex(l + 1, c, r);
                    int cost = grid.wlViaCost();
                    g.addEdge(u, v, cost);
                    g.addEdge(v, u, cost);   // via is normally bidirectional
                }
            }
        }
    }

    return g;
}

std::vector<int> computeVertexCost(const Grid &grid) {
    const int total = totalVertices(grid);
    std::vector<int> costs(total, 0);

    for (int idx = 0; idx < total; ++idx) {
        Coord3D c = grid.fromIndex(idx);

        int demand   = grid.demand(c.layer, c.col, c.row);
        int capacity = grid.capacity(c.layer, c.col, c.row);

        /*
        if (demand >= capacity / 2 ) {
            int overflow = demand - (capacity/2);
            int penalty = 1 << std::min(overflow, 20);  // exponential but capped
            costs[idx] = penalty + 1 ;
        }
        */
        
        
       if (demand >= (capacity/2)) {
            int overflow = demand - capacity / 2 ;
            costs[idx] += 70 * overflow * overflow;
        }
        
        // history penalty
        costs[idx] += historyCost[idx];
    }

    return costs;
}


void updateHistoryCost(const Grid &grid) {
    for (int idx = 0; idx < totalVertices(grid); ++idx) {
        Coord3D c = grid.fromIndex(idx);

        int demand   = grid.demand(c.layer, c.col, c.row);
        int capacity = grid.capacity(c.layer, c.col, c.row);

        if (demand >= capacity) {
            historyCost[idx] += (demand - capacity) * 10000;
        }
    }
}







RoutingResult runRouting(
    Grid &grid,
    const std::vector<Net> &nets
) {
    const int MAX_ITER = 6000;

    RoutingResult bestResult;
    int bestOverflow = INT_MAX;
    const auto startTime = Clock::now();
    const auto TIME_LIMIT = std::chrono::minutes(9);
    bool NetFlag = false;

    auto timeExceeded = [&]() {
    return Clock::now() - startTime >= TIME_LIMIT;
    };

    historyCost.assign(totalVertices(grid), 0);

    for (int iter = 0; iter < MAX_ITER; ++iter) {
        grid.resetDemand();
        RoutingResult result;
        result.nets.reserve(nets.size());

        Graph graph = buildGraphFromGrid(grid);

        for (size_t netIdx = 0; netIdx < nets.size(); ++netIdx) {
            
            const Net &net = nets[netIdx];
            RoutedNet routed;
            routed.name = net.name;

            int src = grid.gcellIndex(
                net.pin1.layer, net.pin1.col, net.pin1.row
            );
            int dst = grid.gcellIndex(
                net.pin2.layer, net.pin2.col, net.pin2.row
            );

            std::vector<int> predecessors;
            std::vector<int> vertexCost = computeVertexCost(grid);

            // dijkstra(graph, src, vertexCost, &predecessors);
            dijkstra(graph, src, dst, vertexCost, &predecessors);
            std::vector<Coord3D> path =
                reconstructPath(grid, src, dst, predecessors);

            if (path.empty()) {
                path = buildFallbackPath(grid, net);
            }

            for (size_t i = 1; i < path.size(); ++i) {
                routed.segments.push_back({path[i - 1], path[i]});
            }

            result.nets.push_back(routed);
            updateDemandAlongPath(grid, netIdx, path);
            if (timeExceeded()) {
                std::cerr << "[TIMEOUT] Stopping net routing at net "
                        << netIdx << "\n";
                NetFlag = true;
                break;
            }
        }

        // Evaluate overflow

        if(NetFlag) {
            break;
        }
        int totalOverflow = 0;
        for (int idx = 0; idx < totalVertices(grid); ++idx) {
            Coord3D c = grid.fromIndex(idx);
            int d = grid.demand(c.layer, c.col, c.row);
            int cap = grid.capacity(c.layer, c.col, c.row);
            if (d > cap)
                totalOverflow += (d - cap);
        }

        std::cerr << "[Iter " << iter
                  << "] Overflow = " << totalOverflow << "\n";

        if (totalOverflow < bestOverflow) {
            bestOverflow = totalOverflow;
            bestResult = result;
        }

        if (totalOverflow == 0)
            break;

        updateHistoryCost(grid);
        if (timeExceeded()) {
            std::cerr << "[TIMEOUT] Returning best result so far\n";
            break;
        }
    }

    return bestResult;
}


bool writeRouteFile(const std::string &filename, const RoutingResult &result) {
    std::ofstream fout(filename);
    if (!fout) return false;

    for (const RoutedNet &net : result.nets) {
        fout << net.name << "\n";
        fout << "(\n";
        for (const Segment &seg : net.segments) {
            fout << seg.from.layer << " " << seg.from.col << " " << seg.from.row << " "
                 << seg.to.layer << " " << seg.to.col << " " << seg.to.row << "\n";
        }
        fout << ")\n";
    }

    return true;
}
