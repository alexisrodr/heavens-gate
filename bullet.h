#ifndef BULLET_H_INCLUDED
#define BULLET_H_INCLUDED
#include <SFML/Graphics.hpp>
#include "animation.h"
#include "collider.h"
#include "player.h"
using namespace sf;

class Bullet{

    public:
        Bullet(Texture* texture);
        ~Bullet();

        void draw(RenderWindow& window);
        void setCurrVelocity(Vector2f vec){currVelocity = vec;}
        void setPos(Vector2f pos);
        void setBulletSize(Vector2f vec){body.setSize(vec);}
        void setMaxSpeed(float x){maxSpeed = x;}
        void fire();

        RectangleShape getBody(){return body;}
        Vector2f getCurrVelocity(){return currVelocity;}
        float getMaxSpeed(){return maxSpeed;}
        Vector2f getPos(){return body.getPosition();}
        Collider GetCollider(){return Collider(body);}

    private:
        RectangleShape body;
        Vector2f currVelocity;
        float maxSpeed;

};


#endif // BULLET_H_INCLUDED
