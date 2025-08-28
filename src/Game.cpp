#include "Game.hpp"
#include <fstream>
#include <cstdlib>

// Loads word list and sets up initial values
Game::Game(sf::Font& f, float s, int fs) : font(f), speed(s), fontSize(fs), score(0), timer(0) {
    std::ifstream file("assets/words.txt");
    std::string w;
    while (file >> w) wordsList.push_back(w);
}

// Called every frame — spawns words, moves them, checks matches
void Game::update(float dt) {
    timer += dt;

    // Spawn a new word every 1.5 seconds
    if (timer > 1.5f) {
        float y = rand() % 650;
        activeWords.emplace_back(wordsList[rand() % wordsList.size()], speed, y);
        timer = 0;
    }

    // Move all active words
    for (auto& w : activeWords)
        w.update(dt);

    // Check if typed word matches any word on screen
    for (auto& w : activeWords) {
        if (w.getText() == typed && w.isActive()) {
            w.deactivate();
            typed.clear();
            score += 10;
        }
    }

    // Remove off-screen or deactivated words
    activeWords.erase(std::remove_if(activeWords.begin(), activeWords.end(),
        [](const Word& w){ return !w.isActive() || w.getX() < -200; }), activeWords.end());
}

// Draws the words, typed input, and score
void Game::draw(sf::RenderWindow& window) {
    for (auto& w : activeWords)
        w.draw(window, font, fontSize);

    // Show typed letters at bottom
    sf::Text t(typed, font, fontSize);
    t.setPosition(10, window.getSize().y - fontSize * 2);
    window.draw(t);

    // Score display
    sf::Text scoreText("Score: " + std::to_string(score), font, 20);
    scoreText.setPosition(10, 10);
    window.draw(scoreText);
}

// Handles user typing
void Game::handleInput(const sf::Event& event) {
    if (event.type == sf::Event::TextEntered) {
        if (event.text.unicode == 8 && !typed.empty()) {
            // Backspace
            typed.pop_back();
        } else if (event.text.unicode < 128) {
            // Normal character
            char c = static_cast<char>(event.text.unicode);
            if (c != '\r' && c != '\n') {
                typed += c;
            }
        }
    }
}

// Returns true if any word reached the left edge
bool Game::isGameOver() {
    for (auto& w : activeWords)
        if (w.getX() < 0) return true;
    return false;
}

int Game::getScore() const {
    return score;
}
