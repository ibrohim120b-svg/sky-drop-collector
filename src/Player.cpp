/*
    Name: Ibrahim Salman
    Project: Sky Drop Collector
    File: Player.cpp
*/

#include "Player.hpp"

Player::Player()
    : position_(0.0f, 0.0f),
      groundY_(0.0f),
      moveSpeed_(820.0f),
      basketWidth_(132.0f),
      basketHeight_(30.0f) {
}

void Player::reset(float x, float groundY) {
    // Player starts on the ground line.
    position_ = {x, groundY};
    groundY_ = groundY;
}

void Player::update(float dt, float windowWidth) {
    float direction = 0.0f;

    // Hold either key to move continuously.
    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Left) || sf::Keyboard::isKeyPressed(sf::Keyboard::A)) {
        direction -= 1.0f;
    }

    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Right) || sf::Keyboard::isKeyPressed(sf::Keyboard::D)) {
        direction += 1.0f;
    }

    position_.x += direction * moveSpeed_ * dt;

    // Keep the basket inside the window.
    const float halfBasket = basketWidth_ / 2.0f;
    if (position_.x < halfBasket) {
        position_.x = halfBasket;
    }

    if (position_.x > windowWidth - halfBasket) {
        position_.x = windowWidth - halfBasket;
    }
}

void Player::draw(sf::RenderWindow& window) const {
    // Draw the character from basic SFML shapes.
    sf::CircleShape shadow(58.0f);
    shadow.setScale(1.0f, 0.22f);
    shadow.setOrigin(58.0f, 58.0f);
    shadow.setPosition(position_.x, groundY_ + 14.0f);
    shadow.setFillColor(sf::Color(24, 32, 42, 45));
    window.draw(shadow);

    sf::RectangleShape body({48.0f, 56.0f});
    body.setOrigin(24.0f, 44.0f);
    body.setPosition(position_.x, groundY_);
    body.setFillColor(sf::Color(47, 111, 178));
    window.draw(body);

    sf::RectangleShape leftLeg({18.0f, 38.0f});
    leftLeg.setOrigin(18.0f, 0.0f);
    leftLeg.setPosition(position_.x - 4.0f, groundY_ - 2.0f);
    leftLeg.setFillColor(sf::Color(23, 67, 111));
    window.draw(leftLeg);

    sf::RectangleShape rightLeg({18.0f, 38.0f});
    rightLeg.setPosition(position_.x + 4.0f, groundY_ - 2.0f);
    rightLeg.setFillColor(sf::Color(23, 67, 111));
    window.draw(rightLeg);

    sf::CircleShape head(20.0f);
    head.setOrigin(20.0f, 20.0f);
    head.setPosition(position_.x, groundY_ - 62.0f);
    head.setFillColor(sf::Color(240, 186, 130));
    window.draw(head);

    // The basket is also the collision area.
    sf::RectangleShape basket({basketWidth_, basketHeight_});
    basket.setOrigin(basketWidth_ / 2.0f, basketHeight_);
    basket.setPosition(position_.x, groundY_);
    basket.setFillColor(sf::Color(154, 98, 47));
    basket.setOutlineThickness(4.0f);
    basket.setOutlineColor(sf::Color(92, 53, 28));
    window.draw(basket);
}

sf::FloatRect Player::basketBounds() const {
    // SFML rectangles use top-left position plus size.
    return {
        position_.x - basketWidth_ / 2.0f,
        groundY_ - basketHeight_,
        basketWidth_,
        basketHeight_
    };
}

float Player::basketTop() const {
    return groundY_ - basketHeight_;
}
