/*
    Name: Ibrahim Salman
    Project: Sky Drop Collector
    File: Game.cpp
*/

#include "Game.hpp"

#include <algorithm>
#include <sstream>

Game::Game()
    : window_(sf::VideoMode(windowWidth_, windowHeight_), "Sky Drop Collector"),
      player_(),
      rng_(std::random_device{}()),
      unitDist_(0.0f, 1.0f),
      state_(State::Playing),
      score_(0),
      lives_(3),
      level_(1),
      spawnTimer_(0.0f),
      nextSpawn_(0.8f) {
    // 60 FPS keeps movement smooth and predictable.
    window_.setFramerateLimit(60);
    reset();
}

void Game::run() {
    while (window_.isOpen()) {
        processEvents();

        // Delta time keeps movement from depending on frame rate.
        const float dt = clock_.restart().asSeconds();
        if (state_ == State::Playing) {
            update(dt);
        }

        render();
    }
}

void Game::processEvents() {
    sf::Event event{};
    while (window_.pollEvent(event)) {
        if (event.type == sf::Event::Closed) {
            window_.close();
        }

        if (event.type == sf::Event::KeyPressed) {
            if (event.key.code == sf::Keyboard::Escape) {
                window_.close();
            }

            if (event.key.code == sf::Keyboard::Space) {
                // Space is pause, resume, or restart depending on the state.
                if (state_ == State::Playing) {
                    state_ = State::Paused;
                    window_.setTitle("Sky Drop Collector - Paused");
                } else if (state_ == State::Paused) {
                    state_ = State::Playing;
                    updateWindowTitle();
                } else {
                    reset();
                }
            }
        }
    }
}

void Game::update(float dt) {
    // Move the player before checking if boxes hit the basket.
    player_.update(dt, static_cast<float>(windowWidth_));
    updateBoxes(dt);
    updateWindowTitle();
}

void Game::render() {
    window_.clear(sf::Color(111, 193, 247));

    // Simple shape-based background.
    sf::RectangleShape horizon({static_cast<float>(windowWidth_), 160.0f});
    horizon.setPosition(0.0f, groundY_ - 160.0f);
    horizon.setFillColor(sf::Color(183, 225, 241));
    window_.draw(horizon);

    sf::RectangleShape ground({static_cast<float>(windowWidth_), windowHeight_ - groundY_});
    ground.setPosition(0.0f, groundY_);
    ground.setFillColor(sf::Color(58, 139, 73));
    window_.draw(ground);

    sf::RectangleShape groundLine({static_cast<float>(windowWidth_), 8.0f});
    groundLine.setPosition(0.0f, groundY_);
    groundLine.setFillColor(sf::Color(40, 99, 52));
    window_.draw(groundLine);

    // Boxes are behind the player/basket.
    for (const Box& box : boxes_) {
        box.draw(window_);
    }

    player_.draw(window_);

    if (state_ == State::Paused || state_ == State::GameOver) {
        // Light overlay for paused and game-over screens.
        sf::RectangleShape overlay({static_cast<float>(windowWidth_), static_cast<float>(windowHeight_)});
        overlay.setFillColor(sf::Color(255, 255, 255, 115));
        window_.draw(overlay);
    }

    window_.display();
}

void Game::reset() {
    // Fresh run values.
    player_.reset(windowWidth_ / 2.0f, groundY_);
    boxes_.clear();
    score_ = 0;
    lives_ = 3;
    level_ = 1;
    spawnTimer_ = 0.0f;
    nextSpawn_ = 0.8f;
    state_ = State::Playing;
    clock_.restart();
    updateWindowTitle();
}

void Game::spawnBox() {
    // Random size and position makes each drop a little different.
    std::uniform_real_distribution<float> sizeDist(24.0f, 72.0f);
    const float size = sizeDist(rng_);

    std::uniform_real_distribution<float> xDist(size, windowWidth_ - size);
    std::uniform_real_distribution<float> rotationDist(-48.0f, 48.0f);
    const float x = xDist(rng_);
    const bool heavy = size > 55.0f;
    // Higher levels make boxes fall faster, but not too quickly.
    const float speed = 95.0f + unitDist_(rng_) * 65.0f + level_ * 12.0f + (heavy ? 12.0f : 0.0f);
    const int value = std::max(1, static_cast<int>(90.0f / size + 0.5f));

    boxes_.emplace_back(x, size, speed, rotationDist(rng_), randomBoxColor(), value);
}

void Game::updateBoxes(float dt) {
    spawnTimer_ += dt;

    if (spawnTimer_ >= nextSpawn_) {
        spawnTimer_ = 0.0f;
        // Higher levels shorten the wait between boxes.
        nextSpawn_ = std::max(0.45f, 0.75f + unitDist_(rng_) * 0.55f - level_ * 0.02f);
        spawnBox();
    }

    const sf::FloatRect basket = player_.basketBounds();

    for (auto it = boxes_.begin(); it != boxes_.end();) {
        it->update(dt);

        const sf::FloatRect boxBounds = it->bounds();
        // Count it as caught when the box overlaps the basket near the rim.
        const bool caught = boxBounds.intersects(basket) && it->bottom() <= basket.top + basket.height + 16.0f;

        if (caught) {
            score_ += it->scoreValue();
            level_ = score_ / 25 + 1;
            it = boxes_.erase(it);
            continue;
        }

        if (boxBounds.top > groundY_ + 12.0f) {
            // Missed boxes cost one life.
            --lives_;
            it = boxes_.erase(it);

            if (lives_ <= 0) {
                state_ = State::GameOver;
                updateWindowTitle();
                return;
            }

            continue;
        }

        ++it;
    }
}

void Game::updateWindowTitle() {
    // Title bar works as a simple HUD.
    std::ostringstream title;
    title << "Sky Drop Collector | Score: " << score_
          << " | Lives: " << lives_
          << " | Level: " << level_;

    if (state_ == State::GameOver) {
        title << " | Game Over - Press Space to restart";
    }

    window_.setTitle(title.str());
}

sf::Color Game::randomBoxColor() {
    // Small color palette for visual variety.
    static const sf::Color colors[] = {
        sf::Color(224, 157, 54),
        sf::Color(233, 189, 84),
        sf::Color(243, 111, 69),
        sf::Color(90, 167, 216),
        sf::Color(157, 96, 65)
    };

    std::uniform_int_distribution<int> colorDist(0, 4);
    return colors[colorDist(rng_)];
}
