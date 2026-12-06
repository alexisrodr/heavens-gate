#include <SFML/Graphics.hpp>
#include <iostream>
#include "enemy2.h"
#include "animation.h"
#include "collider.h"

using namespace sf;

int generateRandom2(int max){

    int randomNumber = rand();
    float random = (randomNumber % max) + 1;
    int myRandom = random;
    return myRandom;

}


Enemy2::Enemy2(Texture* texture, Vector2u imageCount, float switchTime) : animation(texture, imageCount, switchTime){


    row = 0;
    faceRight = true;
    body.setSize(Vector2f(70.f, 70.f));
    body.setFillColor(Color::White);
    body.setOrigin(body.getSize() / 2.0f);
    body.setTexture(texture);

}

Enemy2::~Enemy2(){


}

void Enemy2::init(float speed, int health, Vector2f position){

    this->speed = speed;
    this->health = health;
    body.setPosition(position);

}

bool Enemy2::posMidScreen(float deltaTime, RenderWindow& window){

    Vector2f movement(0.0f, 0.0f);

    if(body.getPosition().y <= 120.0f) movement.y += speed * deltaTime;

    if(movement.x == 0){
            row = 0;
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



    if(body.getPosition().y >= 120.0f) return true;
    else return false;

}

bool Enemy2::posSides(float deltaTime, RenderWindow& window, bool right, float distance){

    Vector2f movement(0.0f, 0.0f);

    if(body.getPosition().x <= distance && right) movement.x += speed * deltaTime;

    if(body.getPosition().x >= distance && !right) movement.x -= speed * deltaTime;

    if(movement.x == 0){
            row = 0;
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



    if(body.getPosition().x >= distance && right) return true;
    else if(body.getPosition().x <= distance && !right) return true;
    else return false;


}

void Enemy2::update(float deltaTime, RenderWindow& window){

    int time = walking.getElapsedTime().asSeconds();

    Vector2f movement(0.0f, 0.0f);


    ///UP
    if(direction == 1) movement.y -= speed * deltaTime;

    ///DOWN
    else if(direction == 2) movement.y += speed * deltaTime;

    ///LEFT
    else if(direction == 3 ) movement.x -= speed * deltaTime;

    ///RIGHT
    else if(direction == 4 ) movement.x += speed * deltaTime;

    else{
        ///no movement
    }

    if(time >= 1){

        direction = generateRandom2(5);
        walking.restart();
    }

    if(movement.x == 0){
            row = 0;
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


void Enemy2::draw(RenderWindow& window){

    window.draw(body);

}
