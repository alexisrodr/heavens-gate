#ifndef PLATFORM_H_INCLUDED
#define PLATFORM_H_INCLUDED
#include <SFML/Graphics.hpp>
#include "collider.h"
using namespace sf;

class Platform{
    public:
        Platform(Texture* texture, Vector2f size, Vector2f position);
        ~Platform();

        void draw(RenderWindow& window);
        Collider GetCollider(){return Collider(body);}

        void setColor(Color color){this->body.setFillColor(color);}

    private:
        RectangleShape body;


};


#endif // PLATFORM_H_INCLUDED
