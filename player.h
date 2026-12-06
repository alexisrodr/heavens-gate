#ifndef PLAYER_H_INCLUDED
#define PLAYER_H_INCLUDED
#include <SFML/Graphics.hpp>
#include "animation.h"
#include "collider.h"
using namespace sf;

class Player{

    public:

        Player(Texture* texture, Vector2u imageCount, float switchTime);
        ~Player();

        void init(float speed, int health);
        void waitingUpdate(float deltaTime, RenderWindow& window);
        void update(float deltaTime, RenderWindow& window);
        void draw(RenderWindow& window);
        void setHealth(int x){health = x;}
        void setSpeed(float x){speed = x;}
        void setColor(Color c){body.setFillColor(c);}

        Vector2f GetPosition(){return body.getPosition();}
        Collider GetCollider(){return Collider(body);}
        int GetHealth(){return health;}
        Vector2f GetCenter(){return Vector2f(body.getPosition().x + (body.getSize().x / 50.0f), body.getPosition().y + (body.getSize().y / 50.0f));}



    private:
        RectangleShape body;
        Animation animation;
        unsigned int row;
        float speed;
        bool faceRight;
        Texture pTexture;
        int health;

};



#endif // PLAYER_H_INCLUDED
