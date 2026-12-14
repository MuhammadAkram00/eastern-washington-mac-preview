#pragma once

#include "map.h"
#include <vector>

class PreviewModel {
public:
    static constexpr int townCount = 13;
    int position() { return world.getPlayerPosition(); }
    int destination() const { return selectedTown; }
    bool selectDestination(int town);
    std::vector<int> route();
    bool travel();
    bool backtrack();
    const std::vector<int>& history() const { return recentTowns; }

private:
    World world;
    int selectedTown = 2;
    std::vector<int> recentTowns;
};
