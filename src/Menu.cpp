#include "Menu.hpp"
#include <fstream>
#include <algorithm>

// Constructor: Sets up menu elements like title and buttons
Menu::Menu(sf::Font& f, sf::RenderWindow& window) : font(f), selectedIndex(0) {
    title.setFont(font);
    title.setString("MonkeyTyper");
    title.setCharacterSize(50);
    title.setFillColor(sf::Color::Red);
    title.setPosition(60, 40);

    // Initialize button labels
    labels = {"Start Game", "Difficulty: Easy", "Font Size: Small", "Switch Font", "Show Scores", "Exit"};

    // Create text objects for each button
    for (int i = 0; i < labels.size(); ++i) {
        sf::Text t(labels[i], font, 30);
        t.setFillColor(sf::Color::Red);
        t.setPosition(90, 130 + i * 70);
        buttons.push_back(t);
    }

    updateLabels(); // Apply initial label values
}

// Updates button labels based on selected difficulty and font size
void Menu::updateLabels() {
    const char* diffs[] = {"Easy", "Medium", "Hard"};
    const char* fonts[] = {"Small", "Medium", "Large"};
    labels[1] = "Difficulty: " + std::string(diffs[difficultyIndex]);
    labels[2] = "Font Size: " + std::string(fonts[fontIndex]);
    for (size_t i = 0; i < buttons.size(); ++i) {
        buttons[i].setString(labels[i]);
    }
}

// Handles all user interactions in the menu (mouse & keyboard)
void Menu::handleEvent(sf::RenderWindow& window, sf::Event& e, float& speed, int& fontSize, State& state, Game*& game,
                       sf::Font*& activeFont, sf::Font& font1, sf::Font& font2) {
    // Highlight hovered button with mouse
    if (e.type == sf::Event::MouseMoved) {
        hovered = -1;
        sf::Vector2f mpos = (sf::Vector2f)sf::Mouse::getPosition(window);
        for (int i = 0; i < buttons.size(); ++i) {
            if (buttons[i].getGlobalBounds().contains(mpos)) {
                hovered = i;
                break;
            }
        }
    }

    // Handle button click
    if (e.type == sf::Event::MouseButtonPressed) {
        hovered = -1;
        sf::Vector2f mpos = (sf::Vector2f)sf::Mouse::getPosition(window);
        for (int i = 0; i < buttons.size(); ++i) {
            if (buttons[i].getGlobalBounds().contains(mpos)) {
                hovered = i;
                break;
            }
        }

        if (hovered != -1) selectedIndex = hovered;

        // Button actions
        switch (hovered) {
            case 0: // Start game
                game = new Game(*activeFont, speed, fontSize);
                state = State::GAME;
                break;
            case 1: // Change difficulty
                difficultyIndex = (difficultyIndex + 1) % 3;
                speed = 100 + difficultyIndex * 50;
                updateLabels();
                break;
            case 2: // Change font size
                fontIndex = (fontIndex + 1) % 3;
                fontSize = 20 + fontIndex * 10;
                updateLabels();
                break;
            case 3: // Toggle font
                activeFont = (activeFont == &font1 ? &font2 : &font1);
                for (auto& b : buttons) b.setFont(*activeFont);
                title.setFont(*activeFont);
                break;
            case 4: { // Load and show top 5 scores
                scores.clear();
                std::ifstream in("assets/scoreboard.txt");
                int s;
                while (in >> s) scores.push_back(s);
                std::sort(scores.begin(), scores.end(), std::greater<>());
                if (scores.size() > 5) scores.resize(5);
                break;
            }
            case 5: // Quit game
                window.close();
                break;
        }
    }

    // Keyboard navigation support
    if (e.type == sf::Event::KeyPressed) {
        if (e.key.code == sf::Keyboard::Up) {
            selectedIndex = (selectedIndex - 1 + buttons.size()) % buttons.size();
        } else if (e.key.code == sf::Keyboard::Down) {
            selectedIndex = (selectedIndex + 1) % buttons.size();
        } else if (e.key.code == sf::Keyboard::Enter) {
            // Same logic as mouse click
            switch (selectedIndex) {
                case 0: game = new Game(*activeFont, speed, fontSize); state = State::GAME; break;
                case 1: difficultyIndex = (difficultyIndex + 1) % 3; speed = 100 + difficultyIndex * 50; updateLabels(); break;
                case 2: fontIndex = (fontIndex + 1) % 3; fontSize = 20 + fontIndex * 10; updateLabels(); break;
                case 3: activeFont = (activeFont == &font1 ? &font2 : &font1);
                        for (auto& b : buttons) b.setFont(*activeFont);
                        title.setFont(*activeFont); break;
                case 4: scores.clear(); {
                        std::ifstream in("assets/scoreboard.txt");
                        int s; while (in >> s) scores.push_back(s);
                        std::sort(scores.begin(), scores.end(), std::greater<>());
                        if (scores.size() > 5) scores.resize(5); } break;
                case 5: window.close(); break;
            }
        } else if (e.key.code == sf::Keyboard::Left || e.key.code == sf::Keyboard::Right) {
            // Change difficulty or font size with arrow keys
            if (selectedIndex == 1) {
                difficultyIndex = (e.key.code == sf::Keyboard::Left) ? (difficultyIndex - 1 + 3) % 3 : (difficultyIndex + 1) % 3;
                speed = 100 + difficultyIndex * 50;
                updateLabels();
            } else if (selectedIndex == 2) {
                fontIndex = (e.key.code == sf::Keyboard::Left) ? (fontIndex - 1 + 3) % 3 : (fontIndex + 1) % 3;
                fontSize = 20 + fontIndex * 10;
                updateLabels();
            }
        }
    }
}

// Draws all menu buttons and score list
void Menu::draw(sf::RenderWindow& window) {
    window.draw(title);

    for (size_t i = 0; i < buttons.size(); ++i) {
        bool isHovered = (i == hovered || i == selectedIndex);
        buttons[i].setFillColor(isHovered ? sf::Color(0, 150, 255) : sf::Color::Red);
        window.draw(buttons[i]);
    }

    for (size_t i = 0; i < scores.size(); ++i) {
        sf::Text scoreText("Score " + std::to_string(i + 1) + ": " + std::to_string(scores[i]), font, 24);
        scoreText.setFillColor(sf::Color::Red);
        scoreText.setPosition(450, 130 + i * 40);
        window.draw(scoreText);
    }
}

// Saves new score to file, keeping only top 5
void Menu::addScore(int score) {
    std::ifstream in("assets/scoreboard.txt");
    int s;
    scores.clear();
    while (in >> s) scores.push_back(s);
    in.close();

    scores.push_back(score);
    std::sort(scores.begin(), scores.end(), std::greater<>());
    if (scores.size() > 5) scores.resize(5);

    std::ofstream out("assets/scoreboard.txt");
    for (int saved : scores)
        out << saved << std::endl;
}
