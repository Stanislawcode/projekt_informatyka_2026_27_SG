#include <SFML/Graphics.hpp>
#include "paddle.h"
#include <SFML/Graphics/Color.hpp>
#include "ball.h"
#include <optional>
#include <stdio.h>
#include <iostream>
#include "brick.h"
#include <vector>
int const HEIGHT = 600;
int const WIDTH = 800;

int const COLLUMN_NUMB = 6;
int const ROW_NUMB = 7;
std::vector<Brick> blocks;
float const BLOCK_HEIGHT = 25.f;
float const BLOCK_WIDTH = (WIDTH - (COLLUMN_NUMB-1)*2.f)/COLLUMN_NUMB;


int main(){

    sf::RenderWindow window(sf::VideoMode({WIDTH, HEIGHT}), "gra");
    Paddle pad1(320.f,500.f,100.f,20.f,10.f);
    Ball p1(400,300,20);
    //Brick b1(pos,sf::Vector2f({BLOCK_WIDTH, BLOCK_HEIGHT}) )
    float dx=10, dy=10;
    window.setFramerateLimit(60);
    sf::Clock time;


    for(int y=0; y<ROW_NUMB;y++){
            int hp=1;
             hp = (y < 1) ? 3 : (y < 3) ? 2 : 1;
            for(int x=0; x<COLLUMN_NUMB;x++){
                sf::Vector2f pos(x*BLOCK_WIDTH, y*BLOCK_HEIGHT);
                blocks.emplace_back(pos,sf::Vector2f(BLOCK_WIDTH, BLOCK_HEIGHT),hp);
            }
        }


      while (window.isOpen())
    {
        while (const std::optional event = window.pollEvent())
        {
            if (event->is<sf::Event::Closed>())
                window.close();
        }


        window.clear(sf::Color::Black);
        
        p1.update(time.restart().asSeconds(),window.getSize());
    
        if (p1.getY() + p1.getRadius()>=HEIGHT){
            std::cout<<"miss! koniec gry\n";
           // break;
        }

        
        


        if(p1.getX() - p1.getRadius() >= pad1.getX() - pad1.getWidth()/2 &&
        p1.getY()+p1.getRadius() >= pad1.getY()-pad1.getHeight()/2 &&
        p1.getX()+p1.getRadius() <= pad1.getX()+pad1.getWidth()/2 &&
        p1.getY()-p1.getRadius() <= pad1.getY()+pad1.getHeight()/2 ){
            bool b=false;
            b=p1.collidePaddle(b);
            p1.setY((pad1.getY()-pad1.getHeight()/2)-p1.getRadius());
            if(b=!false)
            std::cout<<"Ball hit paddle"<<"\n";
        }

        if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::D))
        pad1.moveLeft();
        if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::A))
        pad1.moveRight();
        pad1.clampToBounds(window.getSize());
    
        for (const auto& block : blocks){
            block.draw(window);
        }


        p1.draw(window);
        pad1.draw(window);
        window.display();
    }
   

    return 0;
}