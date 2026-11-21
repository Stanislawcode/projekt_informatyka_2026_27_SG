#include <SFML/Graphics.hpp>

int main()
{
    //wymiarowanie okna
    sf::RenderWindow window(sf::VideoMode({800, 600}), "SFML works!");
    
    //kolo testowe
    sf::CircleShape kolo(100.f);
    kolo.setFillColor(sf::Color::Green);
    
    //prostokat
    sf::RectangleShape prostakat(sf::Vector2f(200,100));
    prostakat.setFillColor(sf::Color::Red);
    prostakat.setPosition(sf::Vector2f(300,400));
    
    //kolo
    sf::CircleShape kolko(50);
    kolko.setFillColor(sf::Color::Blue);
    kolko.setPosition(sf::Vector2f(600,50));
    
    //3-kat
    sf::ConvexShape trikat;
    trikat.setPointCount(3);
    trikat.setPoint(0,sf::Vector2f(400,300));
    trikat.setPoint(1,sf::Vector2f(500,150));
    trikat.setPoint(2,sf::Vector2f(600,300));
    trikat.setFillColor(sf::Color::Green);

    //petla programu
    while (window.isOpen())
    {
        while (const std::optional event = window.pollEvent())
        {
            if (event->is<sf::Event::Closed>())
                window.close();
        }

        window.clear();
        window.draw(kolo);
        window.draw(prostakat);
        window.draw(kolko);
        window.draw(trikat);
        window.display();
    }
}