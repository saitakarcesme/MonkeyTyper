#include <SFML/Graphics.hpp>
#include "Menu.hpp"
#include "Game.hpp"
#include "State.hpp"

int main() {
    sf::RenderWindow window(sf::VideoMode(1024, 720), "MonkeyTyper");

    // Load fonts
    sf::Font font1, font2;
    font1.loadFromFile("assets/fonts/Starjedi.ttf");
    font2.loadFromFile("assets/fonts/Transformers.ttf");
    sf::Font* activeFont = &font1;

    // Load background image
    sf::Texture bgTex;
    bgTex.loadFromFile("assets/images/starwarsbg.png");
    sf::Sprite bg(bgTex);

    // Default settings
    float speed = 100;
    int fontSize = 30;
    State state = State::MENU;

    Menu menu(*activeFont, window);
    Game* game = nullptr;
    sf::Clock clock;

    // Main game loop
    while (window.isOpen()) {
        sf::Event e;
        float dt = clock.restart().asSeconds();

        while (window.pollEvent(e)) {
            if (e.type == sf::Event::Closed) window.close();
            if (state == State::MENU) menu.handleEvent(window, e, speed, fontSize, state, game, activeFont, font1, font2);
            else if (state == State::GAME) game->handleInput(e);
        }

        window.clear();
        window.draw(bg);

        if (state == State::MENU) menu.draw(window);
        else if (state == State::GAME) {
            game->update(dt);
            game->draw(window);
            if (game->isGameOver()) {
                menu.addScore(game->getScore());
                delete game;
                game = nullptr;
                state = State::MENU;
            }
        }

        window.display();
    }

    delete game;
    return 0;
}
