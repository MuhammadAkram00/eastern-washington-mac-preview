#ifdef NDEBUG
#undef NDEBUG
#endif
#include "map.h"
#include <algorithm>
#include <cassert>
#include <iostream>
#include <vector>

static constexpr int townCount = 13;
static constexpr int edges[][3] = {
    {0,1,1}, {0,2,2}, {2,3,3}, {3,4,2}, {4,5,6}, {5,0,10},
    {5,6,5}, {6,7,4}, {7,8,2}, {8,9,4}, {8,10,8}, {9,10,3},
    {10,11,4}, {11,12,2}, {12,0,3}
};

// Match the UI's forward route representation; the original model returns
// routes in reverse order with a repeated endpoint.
static std::vector<int> forwardRoute(World& world, int start, int end) {
    auto route = world.pathfind(start, end);
    std::reverse(route.begin(), route.end());
    route.erase(std::unique(route.begin(), route.end()), route.end());
    return route;
}

static int edgeWeight(int a, int b) {
    for (const auto& edge : edges)
        if ((edge[0] == a && edge[1] == b) || (edge[0] == b && edge[1] == a))
            return edge[2];
    return -1;
}

int main() {
    // Independent Floyd-Warshall oracle for the original weighted town graph.
    int distances[townCount][townCount];
    for (int i=0; i<townCount; ++i)
        for (int j=0; j<townCount; ++j) distances[i][j] = i == j ? 0 : 100000;
    for (const auto& edge : edges)
        distances[edge[0]][edge[1]] = distances[edge[1]][edge[0]] = edge[2];
    for (int k=0; k<townCount; ++k)
        for (int i=0; i<townCount; ++i)
            for (int j=0; j<townCount; ++j)
                distances[i][j] = std::min(distances[i][j], distances[i][k] + distances[k][j]);

    for (int start=0; start<townCount; ++start) {
        for (int end=0; end<townCount; ++end) {
            World world;
            std::vector<int> recorded;
            auto follow = [&](const std::vector<int>& route) {
                for (size_t step=1; step<route.size(); ++step) {
                    recorded.push_back(world.getPlayerPosition());
                    world.movePlayer(route[step]);
                    assert(world.getPlayerPosition() == route[step]);
                }
            };
            follow(forwardRoute(world, 0, start));
            auto route = forwardRoute(world, start, end);
            assert(route.front() == start && route.back() == end);
            int cost = 0;
            for (size_t step=1; step<route.size(); ++step) {
                int weight = edgeWeight(route[step-1], route[step]);
                assert(weight > 0);
                cost += weight;
            }
            assert(cost == distances[start][end]);
            follow(route);
            // A same-town move must not create extra backtracking history.
            world.movePlayer(end);
            for (auto previous=recorded.rbegin(); previous!=recorded.rend(); ++previous) {
                assert(world.backtrackPlayer());
                assert(world.getPlayerPosition() == *previous);
            }
            assert(!world.backtrackPlayer());
            assert(world.getPlayerPosition() == 0);
        }
    }
    World world;
    world.movePlayer(-1);
    world.movePlayer(townCount);
    assert(world.getPlayerPosition() == 0 && !world.backtrackPlayer());
    // Pullman is reachable from Spokane but not connected by a single road.
    world.movePlayer(11);
    assert(world.getPlayerPosition() == 0 && !world.backtrackPlayer());
    std::cout << "PASS: 169 shortest routes, travel through connected towns, "
                 "intermediate backtracking, same-town moves and invalid moves.\n";
}
