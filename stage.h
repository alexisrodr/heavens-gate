#ifndef STAGE_H_INCLUDED
#define STAGE_H_INCLUDED
#include <SFML/Graphics.hpp>
#include "collider.h"
#include "platform.h"
using namespace sf;


void wallCollision(Collider col, Platform wallL, Platform wallR, Platform wallD, Platform wallU1, Platform wallU2){

        wallL.GetCollider().CheckCollision(col, 1.0f);
        wallR.GetCollider().CheckCollision(col, 1.0f);
        wallD.GetCollider().CheckCollision(col, 1.0f);
        wallU1.GetCollider().CheckCollision(col, 1.0f);
        wallU2.GetCollider().CheckCollision(col, 1.0f);

}

void wallDraw(RenderWindow& window, Platform wallL, Platform wallR, Platform wallD, Platform wallU1, Platform wallU2){

        wallL.draw(window);
        wallR.draw(window);
        wallD.draw(window);
        wallU1.draw(window);
        wallU2.draw(window);
}

void floorDraw(RenderWindow& window, Texture *t){

    RectangleShape fbody;

    fbody.setTexture(t);
    fbody.setSize(Vector2f(700, 500));
    fbody.setPosition(Vector2f(50.0f, 50.0f));

    window.draw(fbody);

}

void doorCollision(Collider col, Platform door){

    door.GetCollider().CheckCollision(col, 1.0f);

}




#endif // STAGE_H_INCLUDED
