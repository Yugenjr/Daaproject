#include "Animator.h"

Animator::Animator() : speed(1.f), totalSeconds(0.f), elapsed(0.f), running(false), paused(false) {}

void Animator::setSpeed(float s) { speed = std::max(0.1f, std::min(10.f, s)); }
float Animator::getSpeed() const { return speed; }

void Animator::start(float duration) {
    totalSeconds = std::max(0.0001f, duration);
    elapsed = 0.f;
    running = true;
    paused = false;
}

float Animator::updateAndGetProgress(sf::Time dt) {
    if (!running || paused) return running? (elapsed/totalSeconds) : 0.f;
    elapsed += dt.asSeconds() * speed;
    if (elapsed >= totalSeconds) {
        running = false;
        return 1.f;
    }
    return elapsed / totalSeconds;
}

bool Animator::isRunning() const { return running && !paused; }
void Animator::pause() { if (running) paused = true; }
void Animator::resume() { if (running) paused = false; }
void Animator::reset() { running = false; paused = false; elapsed = 0; totalSeconds = 0; }
