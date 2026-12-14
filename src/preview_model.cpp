#include "preview_model.h"
#include <algorithm>

bool PreviewModel::selectDestination(int town) {
    if (town < 0 || town >= townCount) return false;
    selectedTown = town;
    return true;
}

std::vector<int> PreviewModel::route() {
    auto result = world.pathfind(position(), selectedTown);
    std::reverse(result.begin(), result.end());
    result.erase(std::unique(result.begin(), result.end()), result.end());
    return result;
}

bool PreviewModel::travel() {
    if (position() == selectedTown) return false;
    const auto trip = route();
    for (std::size_t step = 1; step < trip.size(); ++step) {
        int previous = position();
        world.movePlayer(trip[step]);
        if (position() != trip[step]) return false;
        if (position() != previous) recentTowns.push_back(previous);
    }
    return position() == selectedTown;
}

bool PreviewModel::backtrack() {
    int departed = position();
    if (!world.backtrackPlayer()) return false;
    if (!recentTowns.empty()) recentTowns.pop_back();
    selectedTown = departed;
    return true;
}
