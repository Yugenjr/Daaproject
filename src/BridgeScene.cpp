#include "BridgeScene.h"
#include <SFML/Graphics.hpp>
#include <SFML/Window.hpp>
#include <cmath>
#include <iostream>
#include <algorithm>

// Also include headers for Solver, Step, PersonSprite, and Animator if needed:
#include "Solver.h"
#include "App.h"
#include "Step.h"
#include "Animator.h"


BridgeScene::BridgeScene(sf::RenderWindow& win) : window(win) {
    // default fill
}

void BridgeScene::loadAssets(const std::string& assetsPath) {
    haveTextures = false;
    try {
        // Try to load bridge (jpg, png or webp)
        if (bridgeTex.loadFromFile(assetsPath + "/bridge.jpg") || 
            bridgeTex.loadFromFile(assetsPath + "/bridge.png") || 
            bridgeTex.loadFromFile(assetsPath + "/bridge.webp")) {
            bridgeSprite.setTexture(bridgeTex);
            // Scale bridge to fit window nicely
            sf::Vector2u texSize = bridgeTex.getSize();
            float scaleX = 800.f / texSize.x; // Target width
            float scaleY = 400.f / texSize.y; // Target height
            float scale = std::min(scaleX, scaleY); // Keep aspect ratio
            bridgeSprite.setScale(scale, scale);
            bridgeSprite.setPosition(50.f, 50.f); // Center it
        }
        
        // Try to load person texture
        if (personTex.loadFromFile(assetsPath + "/person1.png")) {
            haveTextures = true;
        }
        
        // Try to load torch
        if (torchTex.loadFromFile(assetsPath + "/torch.png")) {
            torchSprite.setTexture(torchTex);
            // Scale torch to be appropriately sized (much smaller)
            torchSprite.setScale(0.15f, 0.15f);
        }
        
        // Try to load font (optional)
        if (!font.loadFromFile(assetsPath + "/font.ttf")) {
            std::cout << "Font not loaded!" << std::endl;
        }
    } catch (...) {
        // Silently handle errors - will use fallback shapes
    }
}

void BridgeScene::setTimes(const std::vector<int>& times) {
    people.clear();
    int n = (int)times.size();
    for (int i = 0; i < n; ++i) {
        PersonSprite p;
        p.id = i;
        p.x = 50.f;
        p.y = 100.f + i*50.f;
        p.shape = sf::CircleShape(18.f);
        p.shape.setFillColor(sf::Color(100 + i*20, 150, 200));
        if (haveTextures) {
            p.useSprite = true;
            p.sprite.setTexture(personTex);
            p.sprite.setScale(0.25f,0.25f);
        }
        people.push_back(p);
    }
}

void BridgeScene::setSolution(const Solution& sol, const std::string& algorithm) {
    currentSolution = sol;
    algorithmName = algorithm;
    currentStep = 0;
    progress = 0.f;
    animator.reset();
}

void BridgeScene::play() { if (!playing) playing = true; }
void BridgeScene::pause() { playing = false; }
void BridgeScene::reset() { currentStep = 0; progress = 0; animator.reset(); playing = false; }
void BridgeScene::setSpeed(float s) { animator.setSpeed(s); }

int BridgeScene::getTotalTime() const { return currentSolution.totalTime; }
std::string BridgeScene::getAlgorithm() const { return algorithmName; }
int BridgeScene::getCurrentStepIndex() const { return currentStep; }

sf::Vector2f BridgeScene::leftPos(int idx) const {
    return sf::Vector2f(100.f, 120.f + idx*50.f);
}
sf::Vector2f BridgeScene::rightPos(int idx) const {
    return sf::Vector2f(700.f, 120.f + idx*50.f);
}

void BridgeScene::update(sf::Time dt) {
    if (!playing) return;
    if (currentStep >= (int)currentSolution.steps.size()) {
        playing = false; return;
    }
    Step s = currentSolution.steps[currentStep];
    float duration = (float)s.time;
    if (!animator.isRunning()) animator.start(duration);
    float prog = animator.updateAndGetProgress(dt);
    // update positions of crossing people
    // map ids to positions
    for (auto &p : people) {
        // default to left or right based on whether their id is currently on left
        // Simple heuristic: determine side by counting their occurrences in past steps
        bool onLeft = true;
        for (int i=0;i<currentStep;i++) {
            Step ps = currentSolution.steps[i];
            bool contains = false;
            for (int id: ps.who) if (id>=0 && id==p.id) contains = true;
            if (contains) {
                onLeft = !ps.leftToRight; // if they crossed L->R, now on right
            }
        }
        // Apply animation for those in current step
        bool active = false;
        for (int id : s.who) if (id >= 0 && id == p.id) active = true;
        sf::Vector2f from = onLeft? leftPos(p.id) : rightPos(p.id);
        sf::Vector2f to = s.leftToRight? rightPos(p.id) : leftPos(p.id);
        if (active) {
            // ease-in-out
            float t = prog;
            float t2 = t*t*(3-2*t);
            p.x = from.x + (to.x - from.x)*t2;
            p.y = from.y + (to.y - from.y)*t2;
            if (prog >= 1.f) {
                animator.reset();
                currentStep++;
            }
        } else {
            // static
            p.x = from.x; p.y = from.y;
        }
    }
    // torch position: follow crossing people or stay on side
    bool torchSet = false;
    if (currentStep < (int)currentSolution.steps.size()) {
        Step cs = currentSolution.steps[currentStep];
        if (!cs.who.empty() && cs.who[0] >= 0) {
            int id = cs.who[0];
            for (auto &p: people) if (p.id==id) {
                torchSprite.setPosition(p.x + 20, p.y + 10); // In front and below
                torchSet = true;
            }
        }
    }
    if (!torchSet) {
        torchSprite.setPosition(720.f, 180.f); // fallback position
    }
}

void BridgeScene::draw() {
    // draw bridge (background)
    window.clear(sf::Color(30,30,40));
    if (haveTextures) {
        window.draw(bridgeSprite);
    } else {
        sf::RectangleShape b(sf::Vector2f(700.f, 140.f));
        b.setFillColor(sf::Color(80,60,40));
        b.setPosition(80.f, 100.f);
        window.draw(b);
    }

    // draw people
    for (auto &p : people) {
        if (p.useSprite && haveTextures) {
            p.sprite.setPosition(p.x, p.y);
            window.draw(p.sprite);
        } else {
            p.shape.setPosition(p.x, p.y);
            window.draw(p.shape);
        }
    }
    // Draw torch after all people, positioned with the person holding it
    if (haveTextures) {
        window.draw(torchSprite);
    } else {
        sf::CircleShape t(8.f);
        t.setFillColor(sf::Color::Yellow);
        t.setPosition(90.f, 90.f);
        window.draw(t);
    }

    // overlay text if font available
    if (font.getInfo().family != "") {
        sf::Text title("Bridge Crossing", font, 24);
        title.setFillColor(sf::Color::Yellow);
        title.setOutlineColor(sf::Color::Black);
        title.setOutlineThickness(2.f);
        title.setPosition(20.f, 10.f);
        window.draw(title);

        sf::Text algo(("Algorithm: " + algorithmName), font, 18);
        algo.setFillColor(sf::Color::Cyan);
        algo.setOutlineColor(sf::Color::Black);
        algo.setOutlineThickness(2.f);
        algo.setPosition(20.f, 45.f);
        window.draw(algo);

        sf::Text total(("Total Time: " + std::to_string(currentSolution.totalTime)), font, 18);
        total.setFillColor(sf::Color::Green);
        total.setOutlineColor(sf::Color::Black);
        total.setOutlineThickness(2.f);
        total.setPosition(20.f, 70.f);
        window.draw(total);
    } else {
        // Avoid constructing sf::Text with a temporary sf::Font() here
        // (that would create a dangling font reference and cause undefined behaviour / crash).
        // Instead draw a simple red banner as a visible fallback message area.
        sf::RectangleShape rect(sf::Vector2f(520.f, 30.f));
        rect.setFillColor(sf::Color(120, 10, 10));
        rect.setPosition(20.f, 10.f);
        window.draw(rect);
        // If you want a textual message here, provide a valid loaded font via loadAssets
        // and then the above `if (font.getInfo().family != "")` branch will draw it.
    }

    window.display();
}
