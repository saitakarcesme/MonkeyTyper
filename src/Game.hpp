#ifndef GAME_HPP
#define GAME_HPP

#include <SFML/Graphics.hpp>
#include <vector>
#include "Word.hpp"

// Handles all logic during active gameplay
class Game {
public:
    Game(sf::Font& f, float s, int fs);         // Set font, speed, and font size
    void update(float dt);                      // Game loop logic
    void draw(sf::RenderWindow& window);        // Draws everything
    void handleInput(const sf::Event& event);   // Handles typed input
    bool isGameOver();                          // Game over check
    int getScore() const;                       // Returns score

private:
    sf::Font& font;
    float speed;
    int fontSize;
    int score;
    float timer;
    std::string typed;

    std::vector<std::string> wordsList; // Word bank
    std::vector<Word> activeWords;      // Words currently on screen

    bool ignoreNextReturn = true;
};

#endif
