#include "App.h"
#include "Solver.h"
#include <fstream>
#include <sstream>
#include <iomanip>
#include <iostream>

App::App() : window(sf::VideoMode(900,500), "Bridge Crossing Simulator") {
    scene = new BridgeScene(window);
    // try loading assets folder relative to executable
    scene->loadAssets("assets");
    // default times
    times = {1,2,5,10};
    scene->setTimes(times);
    currentSolution = Solver::solveBacktracking(times);
    currentAlgo = "Backtracking";
    scene->setSolution(currentSolution, currentAlgo);
}

void saveSolutionToJson(const Solution& sol, const std::vector<int>& times, const std::string& algo) {
    std::ofstream f("solution.json");
    if (!f) return;
    f << "{\n";
    f << "  \"times\": [";
    for (size_t i=0;i<times.size();++i) { if (i) f<<","; f<<times[i]; }
    f << "],\n";
    f<<"  \"algorithm\": \""<<algo<<"\",\n";
    f<<"  \"total_time\": "<<sol.totalTime<<",\n";
    f<<"  \"steps\": [\n";
    for (size_t i=0;i<sol.steps.size();++i) {
        auto &s = sol.steps[i];
        f<<"    {\"who\": [";
        for (size_t j=0;j<s.who.size();++j) { if (j) f<<","; f<<s.who[j]; }
        f<<"], \"direction\": \""<<(s.leftToRight?"L->R":"R->L")<<"\", \"time\": "<<s.time<<"}";
        if (i+1<sol.steps.size()) f<<",";
        f<<"\n";
    }
    f<<"  ]\n}";
}

int App::run() {
    sf::Clock clock;
    while (window.isOpen()) {
        sf::Time dt = clock.restart();
        handleEvents();
        update(dt);
        draw();
    }
    return 0;
}

void App::handleEvents() {
    sf::Event ev;
    while (window.pollEvent(ev)) {
        if (ev.type == sf::Event::Closed) window.close();
        if (ev.type == sf::Event::KeyPressed) {
            std::string keyName;
            switch (ev.key.code) {
                case sf::Keyboard::Space: keyName = "Space"; break;
                case sf::Keyboard::B: keyName = "B"; break;
                case sf::Keyboard::G: keyName = "G"; break;
                case sf::Keyboard::R: keyName = "R"; break;
                default: keyName = std::to_string(ev.key.code); break;
            }
            std::cout << "Key pressed: " << keyName << " (code: " << ev.key.code << ")" << std::endl;
            if (ev.key.code == sf::Keyboard::Space) {
                playing = !playing;
                if (playing) scene->play(); else scene->pause();
            } else if (ev.key.code == sf::Keyboard::B) {
                std::cout << "Switching to Backtracking" << std::endl;
                currentSolution = Solver::solveBacktracking(times);
                currentAlgo = "Backtracking";
                scene->setSolution(currentSolution, currentAlgo);
                scene->reset();
                playing = false;
                saveSolutionToJson(currentSolution, times, currentAlgo);
            } else if (ev.key.code == sf::Keyboard::G) {
                std::cout << "Switching to Greedy" << std::endl;
                currentSolution = Solver::solveGreedy(times);
                currentAlgo = "Greedy";
                scene->setSolution(currentSolution, currentAlgo);
                scene->reset();
                playing = false;
                saveSolutionToJson(currentSolution, times, currentAlgo);
            } else if (ev.key.code == sf::Keyboard::R) {
                std::cout << "Resetting animation" << std::endl;
                scene->reset();
            }
        }
    }
}

void App::update(sf::Time dt) {
    scene->update(dt);
}

void App::draw() {
    scene->draw();
}
