#include <SFML/Graphics.hpp>
#include <optional>
#include "game.h"
#include "menu.h"
#include <iostream>

enum class AppState
{
    Menu,
    Playing,
    Scores,
    Exiting
};

std::optional<GameState> saved;
std::optional<GameState> savefile;

int main()
{
    Game game;
    sf::RenderWindow window(sf::VideoMode({WINDOW_WIDTH, WINDOW_HEIGHT}), "Arkanoid");
    window.setFramerateLimit(120);

    Menu menu(window.getSize().x, window.getSize().y);
    AppState currentState = AppState::Menu;
    sf::Clock clock;

    while (window.isOpen() && currentState != AppState::Exiting)
    {
        sf::Time dt = clock.restart();

        while (const std::optional event = window.pollEvent())
        {
            if (event->is<sf::Event::Closed>())
                window.close();

            if (const auto *key = event->getIf<sf::Event::KeyPressed>())
            {
                if (currentState == AppState::Menu)
                {
                    if (key->code == sf::Keyboard::Key::Up || key->code == sf::Keyboard::Key::W)
                        menu.moveUp();
                    else if (key->code == sf::Keyboard::Key::Down || key->code == sf::Keyboard::Key::S)
                        menu.moveDown();
                    else if (key->code == sf::Keyboard::Key::Enter)
                    {
                        switch (menu.getSelectedItem())
                        {
                        case 0:
                            currentState = AppState::Playing;
                            break;
                        case 1:
                           if (game.loadFromFile("zapis.txt"))
                            {
                                std::cout << "Game loaded!\n";
                                currentState = AppState::Playing;
                            }
                            else
                                std::cout<<"Could not load savefile\n";
                            break;
                        case 2:
                            currentState = AppState::Scores;
                            break;
                        case 3:
                            currentState = AppState::Exiting;
                            break;
                        }
                    }
                }
                else if (key->code == sf::Keyboard::Key::Escape)
                    currentState = AppState::Menu;
                else if (key->code == sf::Keyboard::Key::P && currentState == AppState::Playing)
                {
                    if (game.savetofile()) 
                        std::cout << "Game saved!\n";
                    else                   
                        std::cout << "Save failed!\n"; 
                }
            }
        }

        if (currentState == AppState::Playing && window.hasFocus())
            game.update(dt);

        window.clear(sf::Color::Black);
        if (currentState == AppState::Menu)
            menu.draw(window);
        else if (currentState == AppState::Playing)
            game.render(window);
        window.display();
    }
    return 0;
}