#pragma once
#include <SFML/Graphics.hpp>
#include <vector>
#include "Solver.h"
#include "Animator.h"

struct PersonSprite {
    int id;
    float x,y;
    sf::CircleShape shape;
    sf::Sprite sprite;
    bool useSprite = false;
};

class BridgeScene {
public:
    BridgeScene(sf::RenderWindow& win);
    void loadAssets(const std::string& assetsPath);
    void setTimes(const std::vector<int>& times);
    void setSolution(const Solution& sol, const std::string& algorithm);
    void play();
    void pause();
    void reset();
    void update(sf::Time dt);
    void draw();
    void setSpeed(float s);

    int getTotalTime() const;
    std::string getAlgorithm() const;
    int getCurrentStepIndex() const;

private:
    sf::RenderWindow& window;
    std::vector<PersonSprite> people;
    sf::Texture personTex, torchTex, bridgeTex;
    sf::Sprite bridgeSprite, torchSprite;
    sf::Font font;
    bool haveTextures = false;

    Solution currentSolution;
    std::string algorithmName = "";
    Animator animator;
    int currentStep = 0;
    float progress = 0.f; // step progress
    bool playing = false;

    // helper
    sf::Vector2f leftPos(int idx) const;
    sf::Vector2f rightPos(int idx) const;
};
