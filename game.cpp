#include <SFML/Graphics.hpp>
//#include "ball.cpp"
#include <SFML/Graphics/Color.hpp>
#include "ball.h"
#include <optional>

int main(){
    sf::RenderWindow window(sf::VideoMode({800, 600}), "gra");
    //sf::RenderWindow window(sf::VideoMode(800,600),"gra_test");
    Ball p1(400,300);
    float dx=10, dy=10;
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
    
    
    window.display();
    }
   

    return 0;
}