/*
    Name: Ibrahim Salman
    Project: Sky Drop Collector
    File: Box.hpp
*/

#pragma once

#include <SFML/Graphics.hpp>

// A falling box that the player tries to catch.
class Box {
public:
    Box(float x, float size, float speed, float rotationSpeed, sf::Color color, int value);

    // dt is the frame time in seconds.
    void update(float dt);
    void draw(sf::RenderWindow& window) const;

    // Used by the game for collision and scoring.
    sf::FloatRect bounds() const;
    float bottom() const;
    int scoreValue() const;

private:
    sf::RectangleShape shape_;
    float speed_;
    // Degrees per second. Negative values spin the other way.
    float rotationSpeed_;
    int value_;
};
