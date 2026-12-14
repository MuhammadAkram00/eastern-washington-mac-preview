#include "map.h"
#include <climits>

#define townCount 13

using namespace std;

string towns[13] = {"Spokane", "Spokane-Valley", "Deer-Park", "Kettle-Falls", "Republic", "Wilbur", "Moses-Lake", "Ellensburg", "Yakima", "Tri-Cities", "Washtucna", "Pullman", "Oakesdale"};

int sToLocation(string s) {
    for(int i = 0; i < townCount; i++) {
        if (s == towns[i]) return i;
    }
    return -1;
}

string locToString(int l) {
    if (l >= 0 && l < townCount) {
        return towns[l];
    }
    return "";
}

World::World() {
    towns = townCount;
    map.resize(towns);
    connect(0,1,1); 
    connect(0,2,2); 
    connect(2,3,3); 
    connect(3,4,2); 
    connect(4,5,6); 
    connect(5,0,10);
    connect(5,6,5); 
    connect(6,7,4); 
    connect(7,8,2); 
    connect(8,9,4); 
    connect(8,10,8); 
    connect(9,10,3); 
    connect(10,11,4);
    connect(11,12,2);
    connect(12,0,3); 
    resetDijkstra();
}

void World::connect(int v1, int v2, int w) {
    map[v1].push_back({v2, w});
    map[v2].push_back({v1,w});
}

void World::resetDijkstra() {
    distances.clear();
    previous.clear();
    visited.clear();
    for(int i = 0; i < towns; i++) {
        distances.push_back(INT_MAX);
        previous.push_back(-1);
        visited.push_back(false);
    }
}

int World::findSmallest() {
    int smallest = INT_MAX;
    int index = -1;
    for(int i = 0; i < towns; i++) {
        if(distances[i] < smallest && !visited[i]) {
            smallest = distances[i];
            index = i;
        }
    }
    return index;
}

void World::dijkstra(int start) {
    distances[start] = 0;
    for(int c = 0; c < towns; c++) {
        int u = findSmallest();
        if(u==-1) break;
        visited[u] = true;
        for(int n = 0; n < map[u].size(); n++) {
            int node = map[u][n].first;
            int weight = map[u][n].second;
            if(map[u][n].second > 0 && !visited[map[u][n].first]) {
                int nd = distances[u] + weight;
                if(nd < distances[node]) {
                    distances[node] = nd;
                    previous[node] = u;
                }
            }
        }
    }
}

vector<int> World::reconstructPath(int start, int end) {
    int i = end;
    vector<int> ret;
    ret.push_back(end);
    while(true) {
        if(i == start || i < 0) break;
        ret.push_back(i);
        i = previous[i];
    }
    ret.push_back(start);
    return ret;
}

vector<int> World::pathfind(int start, int end) {
    resetDijkstra();
    dijkstra(start);
    return reconstructPath(start, end);
}

void World::movePlayer(int np) {
    if (np < 0 || np >= towns || np == pos) {
        return;
    }

    bool connected = false;
    for(int i = 0; i < map[pos].size(); i++) {
        if(map[pos][i].first == np) connected = true;
    }

    if(connected) {
        travelHistory.recordMove(pos);
        pos = np;
    } else {
        cout << "Can't move there; no connection!" << endl;
    }
}

bool World::backtrackPlayer() {
    return travelHistory.backtrack(pos);
}

int World::getPlayerPosition() {
    return pos;
}

void World::printPath(vector<int> p) {
    for(int i = p.size() - 1; i > 0; i--) {
        if(i < p.size() - 1 && i >= 1) cout << " -> ";
        cout << locToString(p[i]);
    }
    cout << endl;
}
