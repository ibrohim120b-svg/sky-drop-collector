/*
    Name: Ibrahim Salman
    Project: Sky Drop Collector
    File: Game.hpp
*/

#pragma once

#include "Box.hpp"
#include "Player.hpp"

#include <SFML/Graphics.hpp>
#include <random>
#include <vector>

// Main game controller. It handles the loop, collisions, score, and drawing.
class Game {
public:
    Game();
    void run();

private:
    // Space changes behavior based on the current state.
    enum class State {
        Playing,
        Paused,
        GameOver
    };

    void processEvents();
    void update(float dt);
    void render();
    void reset();

    void spawnBox();
    void updateBoxes(float dt);
    void updateWindowTitle();
    sf::Color randomBoxColor();

    // Fixed dimensions keep the gameplay math simple.
    static constexpr unsigned int windowWidth_ = 960;
    static constexpr unsigned int windowHeight_ = 600;
    static constexpr float groundY_ = 548.0f;

    sf::RenderWindow window_;
    sf::Clock clock_;
    Player player_;
    std::vector<Box> boxes_;

    std::mt19937 rng_;
    std::uniform_real_distribution<float> unitDist_;

    // Main gameplay stats.
    State state_;
    int score_;
    int lives_;
    int level_;
    float spawnTimer_;
    float nextSpawn_;
};
