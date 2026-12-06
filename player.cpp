#include <SFML/Graphics.hpp>
#include "player.h"
#include "animation.h"
#include "collider.h"



Player::Player(Texture* texture, Vector2u imageCount, float switchTime) : animation(texture, imageCount, switchTime){

    row = 3;
    faceRight = false;
    body.setSize(Vector2f(70.0f, 80.0f));
    body.setFillColor(Color::White);
    body.setOrigin(body.getSize() / 2.0f);
    body.setTexture(texture);

}

Player::~Player(){


}

void Player::init(float speed, int health){

    this->speed = speed;
    this->health = health;
    body.setPosition(800 / 2, 450);

}

void Player::waitingUpdate(float deltaTime, RenderWindow& window){

    Vector2f movement(0.0f, 0.0f);
    animation.setSwitchTime(99999999.9f);
    animation.update(row, deltaTime, faceRight);
    body.setTextureRect(animation.uvRect);

    body.move(movement);


}

void Player::update(float deltaTime, RenderWindow& window){

    Vector2f movement(0.0f, 0.0f);

    if(Keyboard::isKeyPressed(Keyboard::Key::A)) movement.x -= speed * deltaTime;

    if(Keyboard::isKeyPressed(Keyboard::Key::D)) movement.x += speed * deltaTime;

    if(Keyboard::isKeyPressed(Keyboard::Key::W)) movement.y -= speed * deltaTime;

    if(Keyboard::isKeyPressed(Keyboard::Key::S)) movement.y += speed * deltaTime;

    if(movement.x == 0){
            row = 3;
            animation.setSwitchTime(99999999.9f);
    }
    else{
        row = 2;
        if(movement.x > 0.0f) faceRight = true;
        else faceRight = false;

        animation.setSwitchTime(0.3f);

    }
    if(movement.y < 0.0f){
            row = 3;
            animation.setSwitchTime(0.3f);
    }

    if(movement.y > 0.0f){
            row = 0;
            animation.setSwitchTime(0.3f);
    }

     animation.update(row, deltaTime, faceRight);
     body.setTextureRect(animation.uvRect);

     body.move(movement);






}

void Player::draw(RenderWindow& window){

    window.draw(body);

}
