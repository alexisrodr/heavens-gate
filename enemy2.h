#ifndef ENEMY2_H_INCLUDED
#define ENEMY2_H_INCLUDED
#include <SFML/Graphics.hpp>
#include "animation.h"
#include "collider.h"

using namespace sf;

class Enemy2{

    public:

        Enemy2(Texture* texture, Vector2u imageCount, float switchTime);
        ~Enemy2();

        void init(float speed, int health, Vector2f position);
        bool posMidScreen(float deltaTime, RenderWindow& window);
        bool posSides(float deltaTime, RenderWindow& window, bool right, float distance);
        void update(float deltaTime, RenderWindow& window);
        void draw(RenderWindow& window);

        void setColor(Color c){body.setFillColor(c);}
        void setHealth(int x){health = x;}
        void setPosition(Vector2f v2f){body.setPosition(v2f);}

        Vector2f GetPosition(){return body.getPosition();}
        Collider GetCollider(){return Collider(body);}
        Vector2f GetCenter(){return Vector2f(body.getPosition().x + (body.getSize().x / 50.0f), body.getPosition().y + (body.getSize().y / 50.0f));}
        int GetHealth(){return health;}
        Clock GetClock(){return walking;}
        RectangleShape GetBody(){return body;}

    private:
        RectangleShape body;
        Animation animation;
        unsigned int row;
        float speed;
        bool faceRight;
        int health;
        int direction = 0;
        Clock walking;

};


#endif // ENEMY2_H_INCLUDED
