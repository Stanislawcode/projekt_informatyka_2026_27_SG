#include <SFML/Graphics.hpp>
#include "paddle.h"
#include <SFML/Graphics/Color.hpp>
#include "ball.h"
#include <optional>
#include <iostream>
#include "brick.h"
#include <vector>
#include <algorithm>
int const HEIGHT = 600;
int const WIDTH = 800;

int const COLLUMN_NUMB = 6;
int const ROW_NUMB = 7;
std::vector<Brick> blocks;
float const BLOCK_HEIGHT = 25.f;
float const BLOCK_WIDTH = (WIDTH - (COLLUMN_NUMB - 1) * 2.f) / COLLUMN_NUMB;

sf::Vector2f paddleposition(320.f, 500.f);
sf::Vector2f paddledimentions(100.f, 20.f);

sf::Vector2f ballorigin(400, 300);
sf::Vector2f ballspeed(100, 100);

int main()
{

    sf::RenderWindow window(sf::VideoMode({WIDTH, HEIGHT}), "arkanoid");
    Paddle pad1(paddleposition, paddledimentions, 10.f);

    Ball p1(ballorigin, ballspeed, 20);
    float ballL = p1.getX() - p1.getRadius();
    float ballR = p1.getX() + p1.getRadius();
    float ballT = p1.getY() - p1.getRadius();
    float ballB = p1.getY() + p1.getRadius();

    window.setFramerateLimit(120);
    sf::Clock time;

    // calculating positions / adding bricks to blocks vector
    for (int y = 0; y < ROW_NUMB; y++)
    {
        int hp = 1;
        if (y == 0)
            hp = 3;
        if (y == 3 || y == 2 || y == 1)
            hp = 2;
        if (y == 6 || y == 5 || y == 4)
            hp = 1;
        for (int x = 0; x < COLLUMN_NUMB; x++)
        {
            sf::Vector2f pos(x * BLOCK_WIDTH + 2.f * 2 * x, y * BLOCK_HEIGHT + 25.f);
            sf::Vector2f size(BLOCK_WIDTH, BLOCK_HEIGHT);
            blocks.emplace_back(pos, size, hp);
        }
    }

    // main event loop
    while (window.isOpen())
    {
        while (const std::optional event = window.pollEvent())
        {
            if (event->is<sf::Event::Closed>())
                window.close();
        }

        window.clear(sf::Color::Black);

        // movment of the ball
        p1.update_ball_position(time.restart().asSeconds());
        p1.WallCollision(window.getSize());

        // for future if ball touch bottom of the screen game ends
        if (p1.getY() + p1.getRadius() >= HEIGHT)
        {
            std::cout << "miss! koniec gry\n";
            // break;
        }

        // collision betwean ball and bricks
        for (Brick &block : blocks)
        {
            if (block.isDestroyed() == false)
            {

                if (!(p1.getX() + p1.getRadius() > block.getPosition().x &&
                      p1.getX() - p1.getRadius() < block.getPosition().x + BLOCK_WIDTH &&
                      p1.getY() + p1.getRadius() > block.getPosition().y &&
                      p1.getY() - p1.getRadius() < block.getPosition().y + BLOCK_HEIGHT))
                    continue;
                {
                    std::cout << "IT HURTS\n";
                    float overlapX = std::min(ballR - block.getPosition().x, (block.getPosition().x + BLOCK_WIDTH) - ballL);
                    float overlapY = std::min(ballB - block.getPosition().y, (block.getPosition().y + BLOCK_HEIGHT) - ballT);
                    bool bounced = false;

                    if (overlapX < overlapY)
                    {
                        bool ballIsLeft = p1.getX() < (block.getPosition().x + (block.getPosition().x + BLOCK_WIDTH)) / 2.f;
                        if ((ballIsLeft && p1.getVelocity().x > 0) || (!ballIsLeft && p1.getVelocity().x < 0))
                        {
                            p1.bounceX();
                            bounced = true;
                        }
                        else
                        {
                            bool ballIsAbove = p1.getY() < (block.getPosition().y + (block.getPosition().y + BLOCK_HEIGHT)) / 2.f;
                            if ((ballIsAbove && p1.getVelocity().y > 0) || (!ballIsAbove && p1.getVelocity().y < 0))
                            {
                                p1.bounceY();
                                bounced = true;
                            }
                        }
                        if (bounced)
                        {
                            block.BallHitBrick();
                            break;
                        }
                    }
                }
            }
        }

        // detekcja paleki przez pilke
        // p1.collision({pad1.getX(),pad1.getY()},{pad1.getWidth(),pad1.getHeight()} );
        if (p1.getX() - p1.getRadius() > pad1.getX() &&
            p1.getY() + p1.getRadius() > pad1.getY() &&
            p1.getX() + p1.getRadius() < pad1.getX() + pad1.getWidth() &&
            p1.getY() - p1.getRadius() < pad1.getY() + pad1.getHeight())
        {
            p1.bounceY();
            p1.setY((pad1.getY() - pad1.getHeight()) - p1.getRadius());
            std::cout << "Ball hit paddle" << "\n";
        }

        // strowanie paletka
        if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::D))
            pad1.moveLeft();
        if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::A))
            pad1.moveRight();
        pad1.clampToBounds(window.getSize());

        // rysowanie z wektroa tzymającego bloki
        for (const auto &block : blocks)
        {
            block.draw(window);
        }

        // baal.exe draw
        p1.draw(window);
        // paddle draw
        pad1.draw(window);
        window.display();
    }

    return 0;
}
