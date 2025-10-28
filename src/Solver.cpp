#include "Solver.h"
#include <algorithm>
#include <limits>
#include <iostream>
#include <unordered_map>
namespace std {
    template<>
    struct hash<std::pair<int, bool>> {
        std::size_t operator()(const std::pair<int, bool>& p) const {
            return std::hash<int>()(p.first) ^ (std::hash<bool>()(p.second) << 1);
        }
    };
}

using namespace std;

// Backtracking helper
namespace {
    // Add torchSide: true if torch is on left, false if on right
    void backtrackRec(const std::vector<int>& times, int leftMask, bool torchLeft, int currentTime, std::vector<Step>& curSteps, int& bestTime, std::vector<Step>& bestSteps, std::unordered_map<std::pair<int,bool>, int, std::hash<std::pair<int,bool>>> &visited, int depth = 0) {
        int n = (int)times.size();
        if (depth > 30) return;
        if (currentTime >= bestTime) return;
        auto state = std::make_pair(leftMask, torchLeft);
        if (visited.count(state) && visited[state] <= currentTime) return;
        visited[state] = currentTime;
        if (leftMask == 0) {
            bestTime = currentTime;
            bestSteps = curSteps;
            return;
        }
        std::vector<int> left;
        for (int i = 0; i < n; ++i) if (leftMask & (1<<i)) left.push_back(i);
        int m = (int)left.size();
        if (torchLeft) {
            // Choose one or two people to cross from left to right
            for (int i = 0; i < m; ++i) {
                for (int j = i; j < m; ++j) {
                    int a = left[i], b = left[j];
                    int stepTime = std::max(times[a], times[b]);
                    int newMask = leftMask;
                    newMask &= ~(1<<a);
                    if (i != j) newMask &= ~(1<<b);
                    Step step;
                    step.leftToRight = true;
                    step.time = stepTime;
                    if (i == j) step.who = {a}; else step.who = {a, b};
                    curSteps.push_back(step);
                    backtrackRec(times, newMask, false, currentTime + stepTime, curSteps, bestTime, bestSteps, visited, depth + 1);
                    curSteps.pop_back();
                }
            }
        } else {
            // Choose one person on right to return
            std::vector<int> right;
            for (int k = 0; k < n; ++k) if (!(leftMask & (1<<k))) right.push_back(k);
            for (int r : right) {
                int returnTime = times[r];
                int maskAfterReturn = leftMask | (1<<r);
                curSteps.push_back(Step{{r}, false, returnTime});
                backtrackRec(times, maskAfterReturn, true, currentTime + returnTime, curSteps, bestTime, bestSteps, visited, depth + 1);
                curSteps.pop_back();
            }
        }
    }
}

Solution Solver::solveBacktracking(const std::vector<int>& times) {
    Solution out;
    int n = (int)times.size();
    if (n < 2) return out;
    int fullMask = (1<<n)-1;
    int bestTime = std::numeric_limits<int>::max();
    std::vector<Step> curSteps, bestSteps;
    std::unordered_map<std::pair<int,bool>, int, std::hash<std::pair<int,bool>>> visited;
    backtrackRec(times, fullMask, true, 0, curSteps, bestTime, bestSteps, visited);
    if (bestTime < std::numeric_limits<int>::max()) {
        out.totalTime = bestTime;
        out.steps = bestSteps;
    }
    return out;
}

// Greedy solver (heuristic)
Solution Solver::solveGreedy(const vector<int>& times) {
    Solution sol;
    int n = (int)times.size();
    if (n < 2) return sol;

    // pair times with original indices
    vector<pair<int,int>> arr;
    for (int i=0;i<n;++i) arr.push_back({times[i], i});
    sort(arr.begin(), arr.end()); // ascending by time

    // Use classic heuristic
    vector<bool> left(n, true);
    auto send = [&](vector<int> who){
        int t = 0;
        for (int id : who) t = max(t, times[id]);
        sol.steps.push_back(Step{who, true, t});
        sol.totalTime += t;
        for (int id: who) left[id] = false;
    };
    auto ret = [&](int who){
        sol.steps.push_back(Step{{who}, false, times[who]});
        sol.totalTime += times[who];
        left[who] = true;
    };

    // build ordered list of indices from fastest to slowest
    vector<int> order;
    for (auto &p: arr) order.push_back(p.second);

    // emulate standard greedy procedure
    // We'll operate on a deque of remaining (by time)
    vector<int> rem = order; // ascending
    while (!rem.empty()) {
        int sz = (int)rem.size();
        if (sz == 1) {
            send({rem[0]});
            rem.clear();
        } else if (sz == 2) {
            send({rem[0], rem[1]});
            rem.clear();
        } else if (sz == 3) {
            // strategy: send fastest with slowest, etc.
            send({rem[0], rem[1]});
            ret(rem[0]);
            send({rem[1], rem[2]});
            rem.clear();
        } else {
            int a = rem[0];
            int b = rem[1];
            int y = rem[sz-2];
            int z = rem[sz-1];
            int strategy1 = times[a] + 2*times[b] + times[z]; // a+b cross, a returns, y+z cross, b returns
            int strategy2 = 2*times[a] + times[y] + times[z]; // a shuttles
            if (strategy1 <= strategy2) {
                send({a,b});
                ret(a);
                send({y,z});
                ret(b);
            } else {
                send({a,z});
                ret(a);
                send({a,y});
                ret(a);
            }
            // remove last two
            rem.pop_back(); rem.pop_back();
        }
    }

    return sol;
}
