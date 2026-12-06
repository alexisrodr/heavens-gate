#ifndef EXTRAS_H_INCLUDED
#define EXTRAS_H_INCLUDED
#include <SFML/Graphics.hpp>
#include <SFML/Audio.hpp>
#include <iostream>
#include <math.h>
#include <cstdlib>
#include <vector>
#include "player.h"
#include "abilities.h"
using namespace sf;

float RandomFloat(float a, float b)
{
    float random = ((float)rand()) / (float)RAND_MAX;
    float diff = b - a;
    float r = random * diff;
    return a + r;
}

void restartClocks(sf::Clock *, int);
/*void restartClocks(Clock c[], int maxNumber){

    for(int i = 0; i < maxNumber; i++){

        c[i].restart();

    }

}*/

void setVectorTrue(bool v[], int tam)
{

    for (int i = 0; i < tam; i++)
    {
        v[i] = true;
    }
}

void setVectorFalse(bool v[], int tam)
{

    for (int i = 0; i < tam; i++)
    {
        v[i] = false;
    }
}

Vector2f GetPlayerAim(RenderWindow &window, Player player)
{

    Vector2f mousePosWindow;
    Vector2f aimDir, aimDirNorm;

    mousePosWindow = Vector2f(Mouse::getPosition(window));
    aimDir = mousePosWindow - player.GetCenter();
    float sqrtNorm = sqrt(pow(aimDir.x, 2) + pow(aimDir.y, 2));
    aimDirNorm = aimDir / sqrtNorm;

    return aimDirNorm;
}

Vector2f GetEnemyAim(Player player, Vector2f EnemyCenter)
{

    Vector2f enemyAimDir, enemyAimDirNorm;

    enemyAimDir = player.GetPosition() - EnemyCenter;
    float EsqrtNorm = sqrt(pow(enemyAimDir.x, 2) + pow(enemyAimDir.y, 2));
    enemyAimDirNorm = enemyAimDir / EsqrtNorm;

    return enemyAimDirNorm;
}

void Events(Event event, RenderWindow &window)
{

    while (window.pollEvent(event))
    {

        if (event.type == event.Closed)
            window.close();
    }
}

////

void Events2(Event event, RenderWindow &window, bool go, int FirstAbility, int SecondAbility, Player *player, int *playerDamage, float *fireLapse, float *mSpeed, Bullet *b1, bool *FirstCD, bool *SecondCD)
{

    while (window.pollEvent(event))
    {

        if (event.type == event.Closed)
            window.close();

        if (event.type == event.KeyReleased)
        {

            if (event.key.code == Keyboard::Q && go && !*FirstCD)
            {
                if (FirstAbility == 0)
                    healing(player);
                if (FirstAbility == 1)
                    shield(player);
                if (FirstAbility == 2)
                    doubleDamage(playerDamage);
                if (FirstAbility == 3)
                    speed(player);
                if (FirstAbility == 4)
                    supershot(fireLapse, b1, playerDamage);
                if (FirstAbility == 5)
                    attackSpeed(fireLapse, b1);
                *FirstCD = true;
            }

            if (event.key.code == Keyboard::E && go && !*SecondCD)
            {
                if (SecondAbility == 0)
                    healing(player);
                if (SecondAbility == 1)
                    shield(player);
                if (SecondAbility == 2)
                    doubleDamage(playerDamage);
                if (SecondAbility == 3)
                    speed(player);
                if (SecondAbility == 4)
                    supershot(fireLapse, b1, playerDamage);
                if (SecondAbility == 5)
                    attackSpeed(fireLapse, b1);
                *SecondCD = true;
            }
        }
    }
}

float getCooldown(int Ability)
{

    if (Ability == 0)
        return 5.0f;
    if (Ability == 1)
        return 12.0f;
    if (Ability == 2)
        return 8.0f;
    if (Ability == 3)
        return 8.0f;
    if (Ability == 4)
        return 15.0f;
    if (Ability == 5)
        return 8.0f;

    return 0;
}

float getTimer(int Ability)
{

    if (Ability == 2)
        return 3.0f;
    if (Ability == 3)
        return 1.5f;
    if (Ability == 4)
        return 1.0f;
    if (Ability == 5)
        return 2.0f;

    return 0;
}

void returnStatus(int Ability, int *playerDamage, float *fireLapse, float *mSpeed, Bullet *b1, Player *player)
{

    if (Ability == 2)
        *playerDamage = 10;

    if (Ability == 4)
    {
        *fireLapse = 0.6f;
        b1->setMaxSpeed(400.0f);
        b1->setBulletSize(Vector2f(11.0f, 11.0f));
    }

    if (Ability == 5)
    {
        *fireLapse = 0.6f;
        b1->setMaxSpeed(400.0f);
    }
    if (Ability == 3)
        player->setSpeed(150.0f);
}

#endif // EXTRAS_H_INCLUDED
