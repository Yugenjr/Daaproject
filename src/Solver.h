#pragma once
#include <vector>
#include <string>

struct Step {
    std::vector<int> who; // indices of people crossing in this step
    bool leftToRight; // true if L->R, false if R->L
    int time; // time taken by this step
};

struct Solution {
    int totalTime = 0;
    std::vector<Step> steps;
};

class Solver {
public:
    // times: vector of crossing times (size 2..6)
    static Solution solveBacktracking(const std::vector<int>& times);
    static Solution solveGreedy(const std::vector<int>& times);
};
