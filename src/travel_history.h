#pragma once

#include<stack>

class TravelHistory{
    public:
    void recordMove(int previousTown){
        previousTowns.push(previousTown);
    }

    bool backtrack(int& previousTown){
        if(previousTowns.empty()){
            return false;
        }

        previousTown = previousTowns.top();
        previousTowns.pop();
        return true;
    }

    private:
    std::stack<int> previousTowns;
};