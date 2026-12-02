#ifndef BRICK_H
#define BRICK_H
#include <SFML/Graphics.hpp>

class Brick : public sf::RectangleShape{
    private:
    int m_LifePoints;
    bool m_isDestroyed;
    static const std::array<sf::Color ,4> m_clorLUT;


    public:
    Brick(sf::Vector2f startPos, sf::Vector2f size, int HP);
    void BallHitBrick();
    void updateColor(int HP, std::array<sf::Color ,4> m_colorLUT){
        if(HP=1);
    };
    bool isDestroyed() const;
    int getHp() const;
    void draw(sf::RenderTarget &target) const{
    if (!m_isDestroyed) 
    target.draw(*this); 
}
};

//void Brick::BallHitBrick(){
//if (m_isDestroyed == true) return;
//else{
//    m_LifePoints = m_LifePoints-1;
//    updateColor();
//    if (m_LifePoints<=0)
//    m_isDestroyed = true;
//}
//}

//bool Brick::isDestroyed() const{
  //  return m_isDestroyed;
//}



#endif