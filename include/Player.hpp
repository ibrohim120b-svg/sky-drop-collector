/*
    Name: Ibrahim Salman
    Project: Sky Drop Collector
    File: Player.hpp
*/

#pragma once

#include <SFML/Graphics.hpp>

// Player character and basket at the bottom of the screen.
class Player {
public:
    Player();

    void reset(float x, float groundY);
    void update(float dt, float windowWidth);
    void draw(sf::RenderWindow& window) const;

    // The game checks this rectangle to see if a box was caught.
    sf::FloatRect basketBounds() const;
    float basketTop() const;

private:
    sf::Vector2f position_;
    float groundY_;
    float moveSpeed_;
    float basketWidth_;
    float basketHeight_;
};
