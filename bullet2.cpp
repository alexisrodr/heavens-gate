#ifndef BULLET2_CPP_INCLUDED
#define BULLET2_CPP_INCLUDED
#include <SFML/Graphics.hpp>
#include "bullet2.h"
using namespace sf;


Bullet2::Bullet2(Texture* texture){

    this ->maxSpeed = 150.0f;
    this->currVelocity = Vector2f (0.f, 0.f);
    body.setSize(Vector2f(50.0f, 50.0f));
    this->body.setFillColor(Color::White);
    this->body.setTexture(texture);


}

Bullet2::~Bullet2(){


}

void Bullet2::draw(RenderWindow& window){

    window.draw(body);

}

void Bullet2::setPos(Vector2f pos){

    body.setPosition(pos);

}

void Bullet2::fire(){

    body.move(currVelocity);

}


#endif // BULLET2_CPP_INCLUDED
