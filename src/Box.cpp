/*
    Name: Ibrahim Salman
    Project: Sky Drop Collector
    File: Box.cpp
*/

#include "Box.hpp"

Box::Box(float x, float size, float speed, float rotationSpeed, sf::Color color, int value)
    : speed_(speed),
      rotationSpeed_(rotationSpeed),
      value_(value) {
    // Center origin makes the box rotate around its middle.
    shape_.setSize({size, size});
    shape_.setOrigin(size / 2.0f, size / 2.0f);
    shape_.setPosition(x, -size);
    shape_.setFillColor(color);
    shape_.setOutlineThickness(3.0f);
    shape_.setOutlineColor(sf::Color(50, 37, 30, 170));
}

void Box::update(float dt) {
    // Move down every frame and rotate a little for visual effect.
    shape_.move(0.0f, speed_ * dt);
    shape_.rotate(rotationSpeed_ * dt);
}

void Box::draw(sf::RenderWindow& window) const {
    window.draw(shape_);
}

sf::FloatRect Box::bounds() const {
    return shape_.getGlobalBounds();
}

float Box::bottom() const {
    const sf::FloatRect rect = bounds();
    return rect.top + rect.height;
}

int Box::scoreValue() const {
    return value_;
}
