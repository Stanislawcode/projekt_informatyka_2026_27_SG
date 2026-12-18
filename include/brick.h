#ifndef BRICK_H
#define BRICK_H
#include <SFML/Graphics.hpp>
#include <array>

class Brick : public sf::RectangleShape
{
private:
    int m_LifePoints;
    bool m_isDestroyed;
    static const std::array<sf::Color, 4> m_colorLUT;
    int m_pionts;

public:
    Brick(sf::Vector2f startPos, sf::Vector2f size, int HP, int points);

    void BallHitBrick();
    void updateColor();

    bool isDestroyed() const;
    int getPoints() const { return m_pionts; };
    int getHP() const { return m_LifePoints; };

    void draw(sf::RenderTarget &target) const
    {
        if (!isDestroyed())
            target.draw(*this);
    }
};

#endif