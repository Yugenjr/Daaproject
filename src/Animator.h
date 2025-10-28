#pragma once
#include <SFML/System.hpp>
#include <vector>

class Animator {
public:
    Animator();

    // playback speed multiplier (0.5 .. 3.0)
    void setSpeed(float s);
    float getSpeed() const;

    // start a new animation of duration (seconds)
    void start(float duration);
    // returns progress [0..1]
    float updateAndGetProgress(sf::Time dt);
    bool isRunning() const;
    void pause();
    void resume();
    void reset();
private:
    float speed;
    float totalSeconds;
    float elapsed;
    bool running;
    bool paused;
};
