#pragma once
#include <SFML/Graphics.hpp>
#include "Game.hpp"
#include "State.hpp"
#include <vector>
#include <string>

// Menu system that lets player configure and start the game
class Menu {
public:
    Menu(sf::Font& font, sf::RenderWindow& window);
    void draw(sf::RenderWindow& window);
    void handleEvent(sf::RenderWindow& window, sf::Event& event, float& speed, int& fontSize, State& state, Game*& game,
                     sf::Font*& activeFont, sf::Font& font1, sf::Font& font2);
    void addScore(int score);

private:
    sf::Font& font;
    sf::Text title;
    std::vector<sf::Text> buttons;
    std::vector<std::string> labels;

    int hovered = -1;
    int difficultyIndex = 0;
    int fontIndex = 0;
    int selectedIndex = 0;

    std::vector<int> scores;

    void updateHover(sf::RenderWindow& window);
    void updateLabels();
};
