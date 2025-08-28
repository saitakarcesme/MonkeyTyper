#pragma once
#include <SFML/Graphics.hpp>
#include <string>

// Represents a single word that moves across the screen.
class Word {
public:
    Word(std::string t, float s, float y);            // Constructor
    void update(float dt);                            // Moves the word
    void draw(sf::RenderWindow& window, sf::Font& font, int size); // Draws it
    std::string getText() const;                      // Returns the text
    float getX() const;                               // Returns X position
    bool isActive() const;                            // True if still in play
    void deactivate();                                // Deactivates the word

private:
    std::string text; // Actual word
    float x, y;       // Position
    float speed;      // Movement speed
    bool active;      // Is the word still visible & relevant
};
