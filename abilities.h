#ifndef ABILITIES_H_INCLUDED
#define ABILITIES_H_INCLUDED
#include <SFML/Graphics.hpp>
#include <SFML/Audio.hpp>
#include <iostream>
#include "player.h"
#include "bullet.h"
using namespace sf;

void healing(Player *player){

    int currentHealth = player->GetHealth();

    if(currentHealth > 0 && currentHealth < 60){

        player->setHealth(currentHealth + 40);

    }
    else{
        player->setHealth(100);
    }

}

void shield(Player *player){

    int currentHealth = player->GetHealth();

    if(currentHealth <= 100) player->setHealth(currentHealth + 30);

}

void doubleDamage(int *playerDamage){

    *playerDamage = *playerDamage * 2;
    std::cout<< *playerDamage;

}

void attackSpeed(float *fireLapse, Bullet *b1){

    *fireLapse = 0.1f;
    b1->setMaxSpeed(550.0f);

}

void speed(Player *player){

    player->setSpeed(350.0f);

}

void supershot(float *fireLapse, Bullet *b1, int *playerDamage){

    *fireLapse = 0.9f;
    b1->setMaxSpeed(550.0f);
    b1->setBulletSize(Vector2f(30.0f, 30.0f));
    *playerDamage = *playerDamage * 6;
    std::cout<< *fireLapse;

}


#endif // ABILITIES_H_INCLUDED
