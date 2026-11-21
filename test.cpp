#include <SFML/Graphics.hpp>
#include <math.h>
#include <stdio.h>
#include <SFML/Graphics/Color.hpp>

class Ball{
    private:
    int x;
    int y;
    int vx;
    int vy;
    int r;
    sf::CircleShape body;
    

    public:
    Ball(int Sx, int Sy, int Svx, int Svy, int Sr);
    void move();
    void bounce_x();
    void bounce_y();
    bool wall_hit();
    int getX(){return x;};
    int getY(){return y;};
    int getVX(){return vx;};
    int getVY(){return vy;};
    void render(sf::RenderWindow &window);
    virtual ~Ball();

};
class Paddle{
    private:
    int x;
    int y;
    int vx;
    int width;

    public:
    Paddle(int Gx, int Gy, int Gvx, int Gwidth);
    void move();
    void bounce_x();
    bool wall_hit();
    int getX(){return x;};
    int getY(){return y;};
    int getVX(){return vx;};
    int getWidth(){return width;};

};
//sterowanie paletką
Paddle::Paddle(int Gx, int Gy, int Gvx, int Gwidth){
    if(Gx<0){
        x = 100;
    }else{
        x = Gx;
    };
    if (Gwidth<0){
        width = 50;
    }else{
        width = Gwidth;
    };
    y = Gy;
    vx = Gvx;
};
void Paddle::move(){
    x=x+vx;
};



Ball::Ball(int Sx, int Sy, int Svx, int Svy, int Sr){
    body(Sr);
    if(Sx<0){
        x=100;
    }else{
        x=Sx;
    };
    if(Sy<0){
        y=100;
    }else{
        y=Sy;
    };
};
void Ball::move(){
    x=x+vx;
    y=y+vy;
};
void Ball::bounce_x(){
    vx=-vx;
};
void Ball::bounce_y(){
    vy=-vy;
};
bool Ball::wall_hit(){
    bool k=false;
    if(getX()<0||getX()>800){
        bounce_x();
    };
    if(getY()<0||getY()>600){
        bounce_x;
    }
}
void Ball::render(sf::RenderWindow &window){
    body.setFillColor(sf::Color::Green);
	window.draw(body);
}



int main(){
    sf::RenderWindow window(sf::VideoMode({800, 600}), "Le_game");




    while (window.isOpen())
    {
        while (const std::optional event = window.pollEvent())
        {
            if (event->is<sf::Event::Closed>())
                window.close();
        }
    };
};