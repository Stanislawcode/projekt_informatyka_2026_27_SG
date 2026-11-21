#include <SFML/Graphics.hpp>
#include <SFML/Graphics/Color.hpp>
int main()
{
    //wymiarowanie okna
    sf::RenderWindow window(sf::VideoMode({800, 600}), "Domek");
    //tworzenie tla
    sf::RectangleShape tlo(sf::Vector2f(800,600));
    tlo.setFillColor(sf::Color::Blue);
    //tworzenie ziemi
    sf::RectangleShape ground(sf::Vector2f(800,50));
    ground.setPosition(sf::Vector2f(0,550));
    ground.setFillColor(sf::Color(107, 200, 8));
   
    //liscie drzewa
    sf::CircleShape kolo(100.f);
    kolo.setFillColor(sf::Color::Green);
    kolo.setPosition(sf::Vector2f(500,200));
    //drzewo
    sf::RectangleShape prostakat(sf::Vector2f(50,200));
    prostakat.setFillColor(sf::Color(188, 91, 0));
    prostakat.setPosition(sf::Vector2f(575,350));
    
    //sloneczko
    sf::CircleShape kolko(50);
    kolko.setFillColor(sf::Color::Yellow);
    kolko.setPosition(sf::Vector2f(600,50));
    
    //dach
    sf::ConvexShape trikat;
    trikat.setPointCount(3);
    trikat.setPoint(0,sf::Vector2f(500,400));
    trikat.setPoint(1,sf::Vector2f(600,250));
    trikat.setPoint(2,sf::Vector2f(700,400));
    trikat.setFillColor(sf::Color::Red);
    trikat.setPosition(sf::Vector2f(-450,-50));
    //dom
    sf::RectangleShape dom(sf::Vector2f(200,200));
    dom.setFillColor(sf::Color(188, 91, 0));
    dom.setPosition(sf::Vector2f(50,350));
    
    //petla programu
    while (window.isOpen())
    {
        while (const std::optional event = window.pollEvent())
        {
            if (event->is<sf::Event::Closed>())
                window.close();
        }

        window.clear();
        window.draw(tlo);
        window.draw(ground);
        window.draw(prostakat);
        window.draw(kolo);
        window.draw(dom);        
        window.draw(kolko);
        window.draw(trikat);
        window.display();
    }
}