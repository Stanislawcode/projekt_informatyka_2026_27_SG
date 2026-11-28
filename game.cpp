#include <SFML/Graphics.hpp>
#include "paddle.h"
#include <SFML/Graphics/Color.hpp>
#include "ball.h"
#include <optional>
#include <stdio.h>
#include <iostream>
int const HEIGHT = 600;
int const WIDTH = 800;

int main(){
    sf::RenderWindow window(sf::VideoMode({WIDTH, HEIGHT}), "gra");
    Paddle pad1(320.f,500.f,100.f,20.f,10.f);
    Ball p1(400,300,20);
    float dx=10, dy=10;
    window.setFramerateLimit(60);
    sf::Clock time;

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
    

        p1.draw(window);
        pad1.draw(window);
        window.display();
    }
   

    return 0;
}