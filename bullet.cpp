#include <SFML/Graphics.hpp>
#include "bullet.h"
#include "player.h"
using namespace sf;


Bullet::Bullet(Texture* texture){

    this ->maxSpeed = 400.0f;
    this->currVelocity = Vector2f (0.f, 0.f);
    this->body.setSize(Vector2f(11.f, 11.f));
    this->body.setFillColor(Color::White);
    this->body.setTexture(texture);


}

Bullet::~Bullet(){


}

void Bullet::draw(RenderWindow& window){

    window.draw(body);

}

void Bullet::setPos(Vector2f pos){

    body.setPosition(pos);

}

void Bullet::fire(){

    body.move(currVelocity);

}
