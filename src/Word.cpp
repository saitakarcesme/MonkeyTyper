#include "Word.hpp"

// Constructor: creates a word with given text, speed, and Y position.
// Starts from the right edge (x = 1024), active by default.
Word::Word(std::string t, float s, float yPos) : text(t), speed(s), x(1024), y(yPos), active(true) {}

// Moves the word left based on speed and delta time.
void Word::update(float dt) {
    x -= speed * dt;
}

// Draws the word on the window if it's active.
void Word::draw(sf::RenderWindow& window, sf::Font& font, int size) {
    if (!active) return;
    sf::Text t(text, font, size);
    t.setPosition(x, y);
    window.draw(t);
}

// Getters & utility functions
std::string Word::getText() const { return text; }
float Word::getX() const { return x; }
bool Word::isActive() const { return active; }
void Word::deactivate() { active = false; }
