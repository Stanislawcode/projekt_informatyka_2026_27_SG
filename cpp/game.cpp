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


sf::Vector2f ballspeed(100, 100);

bool game_start = false;

int main()
{

    sf::RenderWindow window(sf::VideoMode({WIDTH, HEIGHT}), "arkanoid");
    Paddle pad1(paddleposition, paddledimentions, 10.f);
    sf::Vector2f ballorigin(pad1.getX()+pad1.getWidth()/2,pad1.getY()-pad1.getHeight()/2 );
    Ball p1(ballorigin, ballspeed, 20);
    while(game_start){
        p1.setX(ballorigin.x);
    }
    window.setFramerateLimit(120);
    
    
    sf::Clock time;
    time.stop();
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
        
        if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Space))
            game_start = true;
        
        
        // movment of the ball


        if (game_start){
            time.start();
            p1.update_ball_position(time.restart().asSeconds());
        }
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
            if (block.isDestroyed())continue; 
            float width = block.getSize().x;
            float height = block.getSize().y;
            float centerx = block.getPosition().x + block.getSize().x / 2.f;
            float centery = block.getPosition().y + block.getSize().y / 2.f;
            float dx = p1.getX() - centerx;
            float dy = p1.getY() - centery;

            if (std::abs(dx)>= width/2.f + p1.getRadius() || std::abs(dy) >= height/2.f + p1.getRadius())continue;
            if (std::abs(dx)/(width/2.f + p1.getRadius()) > std::abs(dy)/(height/2.f + p1.getRadius()))
            {
                if(dx<0)p1.goLeft();
                else p1.goRight();
            }
            else
            {
                if (dy < 0) p1.goUp();    
                else p1.goDown();
            }
            block.BallHitBrick();
            break;
        }

        // detekcja paleki przez pilke
        if (p1.getX() - p1.getRadius() > pad1.getX() &&
            p1.getY() + p1.getRadius() > pad1.getY() &&
            p1.getX() + p1.getRadius() < pad1.getX() + pad1.getWidth() &&
            p1.getY() - p1.getRadius() < pad1.getY() + pad1.getHeight())
        {
            p1.bounceY();
            p1.setY(pad1.getY()-p1.getRadius());
            std::cout << "Ball hit paddle" << "\n";
        }

        // strowanie paletka
        if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::D))
            pad1.moveRight();
        if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::A))
            pad1.moveLeft();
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
