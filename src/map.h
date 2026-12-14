#pragma once

#include <iostream>
#include <vector>
#include <string>
#include "travel_history.h"

using namespace std;

int sToLocation(string s);

string locToString(int l);

class World {
    private:
        vector<vector<pair<int,int>>> map;
        vector<int> distances;
        vector<int> previous;
        vector<bool> visited;
        int pos = 0;
        TravelHistory travelHistory;
        int towns;

        void connect(int v1, int v2, int w);
        int findSmallest();
        void dijkstra(int start);
        vector<int> reconstructPath(int start, int end);
        void resetDijkstra();

    public:
        World();

        int getPlayerPosition();
        vector<int> pathfind(int start, int end);
        void movePlayer(int np);
        bool backtrackPlayer();
        void printPath(vector<int> p);
};
