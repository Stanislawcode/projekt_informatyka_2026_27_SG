#include <SFML/Graphics.hpp>
#include "paddle.h"
#include <SFML/Graphics/Color.hpp>
#include "ball.h"
#include <optional>

int main(){
    sf::RenderWindow window(sf::VideoMode({800, 600}), "gra");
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
        p1.draw(window);
        pad1.draw(window);
        if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::D))
        pad1.moveLeft();
        if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::A))
        pad1.moveRight();
        pad1.clampToBounds(window.getSize());
        
        float r = p1.getRadius();
        float ball_L = p1.getX()-r;
        float ball_R = p1.getX()+r;
        float ball_B = p1.getY()-r;
        float ball_T = p1.getY()+r;

        float padd_L = pad1.getX() - pad1.getWidth() / 2.f;
        float padd_R = pad1.getX() + pad1.getWidth() / 2.f;
        float padd_T = pad1.getY() + pad1.getHeight() / 2.f;
        float padd_B = pad1.getY() - pad1.getHeight() / 2.f;
        if(ball_R>padd_L && ball_L<padd_R && ball_B>padd_T && ball_T<padd_B){
            p1.bounceUp();
            p1.setY(padd_T - r);
        }


        window.display();
    }
   

    return 0;
}