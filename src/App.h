#pragma once
#include <SFML/Graphics.hpp>
#include <vector>
#include <string>
#include "Solver.h"
#include "BridgeScene.h"

class App {
public:
    App();
    int run();
private:
    void handleEvents();
    void update(sf::Time dt);
    void draw();

    sf::RenderWindow window;
    BridgeScene* scene;
    std::vector<int> times;
    Solution currentSolution;
    std::string currentAlgo;

    // UI simple state
    bool playing = false;
    float speed = 1.0f;
};
