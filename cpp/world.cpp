#include "world.h"
#include <iostream>
#include <SFML/Graphics.hpp>
#include <algorithm>

World::World(Paddle paddle, Ball ball,Window window, std::vector<std::unique_ptr<Brick>> bricks):
m_ball(ball),
m_paddle(paddle),
m_window(window),
m_bricks(std::move(bricks))
{};

void World::handleWalls(){
    m_ball.WallCollision(m_window.getSize());
    
    if (m_ball.getY() + m_ball.getRadius() >= m_window.getSize().x)
        {
            std::cout << "miss! koniec gry\n";
            // break;
            // koniec gry funkcja jak zrobie (niedługo)
        }
}
void World::handleBrickHit(){
    for (Brick &block : m_bricks)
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
}