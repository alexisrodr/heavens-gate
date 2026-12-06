#ifndef SCENEGAME4_H_INCLUDED
#define SCENEGAME4_H_INCLUDED
#include <SFML/Graphics.hpp>
#include <SFML/Audio.hpp>
#include <iostream>
#include <math.h>
#include <cstdlib>
#include <vector>
#include "textures.h"
#include "animation.h"
#include "hud.h"
#include "player.h"
#include "platform.h"
#include "bullet.h"
#include "bullet2.h"
#include "stage.h"
#include "enemy.h"
#include "extras.h"
#include "data.h"
#include "abilities.h"
using namespace sf;


int juego4(RenderWindow &window){

    ///TEXTURES///
    Texture textures[23];
    loadTextures(textures);


    ///BULLETS///
    Bullet b1(&textures[5]);
    Bullet2 b2(&textures[22]);

    ///PLAYER///
    Player player(&textures[0], Vector2u(3, 4), 0.3f);

    ///ENEMIES///
    Enemy enemy(&textures[21], Vector2u(3, 4), 0.3f);

    ///CLOCKS///
    Clock clock[3], firingClock[3], c1, c2, CD1, CD2, CDclock1, CDclock2;

    ///STAGE///
    Platform wallL(&textures[9], Vector2f(50.0f, 600.0f), Vector2f(25.0f, 300.0f));
    Platform wallR(&textures[8], Vector2f(50.0f, 600.0f), Vector2f(775.0f, 300.0f));
    Platform wallD(&textures[3], Vector2f(700.0f, 50.0f), Vector2f(400.0f, 575.0f));
    Platform wallU1(&textures[2], Vector2f(300.0f, 50.0f), Vector2f(200.0f, 25.0f));
    Platform wallU2(&textures[2], Vector2f(300.0f, 50.0f), Vector2f(600.0f, 25.0f));
    Platform door(&textures[4], Vector2f(100.0f, 10.0f), Vector2f(400.0f, 45.0f));

    ///INIT///
    bool game = false, clocks, vColor[3], dead[3], playerDead = false, timer = true;
    bool init = true, FirstCD = false, SecondCD = false, timer2 = true, timer3 = true;
    bool ready[3], ready2[3];
    bool pColor = true;
    Clock cc;
    Event event;
    setVectorFalse(ready, 3);
    setVectorFalse(ready2, 3);
    setVectorFalse(dead, 3);

    ///VECTORES///
    std::vector<Bullet> bullets;
    std::vector<Bullet2> ebullets;
    std::vector<Enemy> enemies;

    ///MOUSE///
    Vector2f aimDirNorm, enemyAimDirNorm;


    ///VALUES///
    float enemyFireLapse[3];
    float deltaTime = 0.0f;
    float mSpeed = 150.0f;
    float fireTime, enemyFireTime[3];
    float fireLapse = 0.6f;
    bool go = false;
    int playerDamage = 10;


    ///COLLIDERS///
    Collider col = player.GetCollider();

    ///DATA///
    float elapsedTime = 0;
    Data data;
    data.leerEnDisco();
    int FirstAbility = data.getFirstAbility();
    int SecondAbility = data.getSecondAbility();
    int TotalPoints = data.getPoints();
    int TotalTime = data.getTime();

    while(window.isOpen() && (game || init) ){

        if(init && !game){
            player.init(mSpeed, 100);
            setVectorTrue(vColor, 3);
            for(int i = 0; i < 3; i++) enemies.push_back(Enemy(enemy));
            for(int i = 0; i < 3; i++) enemies[i].setColor(Color(232, 247, 246));
            enemies[0].init(120.0f, 300, Vector2f(400, 0));
            enemies[1].init(120.0f, 300, Vector2f(400, -70));
            enemies[2].init(120.0f, 300, Vector2f(400, -140));
            restartClocks(clock, 3);
            game = clocks = true;
            init = false;
        }

        if(game && !init){

            enemyFireLapse[0] = RandomFloat(0.3f, 0.6f);
            enemyFireLapse[1] = RandomFloat(0.3f, 0.6f);
            enemyFireLapse[2] = RandomFloat(0.3f, 0.6f);
            deltaTime = clock[0].restart().asSeconds();
            fireTime = clock[1].getElapsedTime().asSeconds();
            elapsedTime = clock[2].getElapsedTime().asSeconds();
            enemyFireTime[0] = firingClock[0].getElapsedTime().asSeconds();
            enemyFireTime[1] = firingClock[1].getElapsedTime().asSeconds();
            enemyFireTime[2] = firingClock[2].getElapsedTime().asSeconds();

        /////////////////////////////////MOUSE//////////////////////////////////////

            aimDirNorm = GetPlayerAim(window, player);

        ////////////////////////////////EVENTS//////////////////////////////////////

            Events2(event, window, go, FirstAbility, SecondAbility, &player, &playerDamage, &fireLapse, &mSpeed, &b1, &FirstCD, &SecondCD);


        ////////////////////////////////UPDATE//////////////////////////////////////

        if(!go){

            player.waitingUpdate(deltaTime, window);

            for(size_t j=0; j < enemies.size(); j++) ready[j] = enemies[j].posMidScreen(deltaTime, window);

            if(ready[0]) ready2[0] = enemies[0].posSides(deltaTime, window, false, 200.0f);

            if(ready[1]) ready2[1] = enemies[1].posSides(deltaTime, window, true, 600.0f);

            if(ready2[0] && ready2[1]) go = true;

        }


        if(go){

            for(size_t j=0; j < enemies.size(); j++) enemies[j].update(deltaTime, window);

            player.update(deltaTime, window);

            if(Mouse::isButtonPressed(Mouse::Left) && fireTime > fireLapse){

                b1.setPos(player.GetCenter());
                b1.setCurrVelocity(aimDirNorm * (b1.getMaxSpeed() * deltaTime));
                bullets.push_back(Bullet(b1));
                clock[1].restart();

            }

            if(enemyFireTime[0] > enemyFireLapse[0]){

                    enemyAimDirNorm = GetEnemyAim(player, enemies[0].GetCenter());

                    b2.setPos(enemies[0].GetCenter());
                    b2.setBulletSize(Vector2f(17.0f, 17.0f));
                    b2.setMaxSpeed(300.0f);
                    b2.setCurrVelocity(enemyAimDirNorm * (b2.getMaxSpeed() * deltaTime));
                    ebullets.push_back(Bullet2(b2));
                    firingClock[0].restart();

            }

            if(enemyFireTime[1] > enemyFireLapse[1]){

                    enemyAimDirNorm = GetEnemyAim(player, enemies[1].GetCenter());

                    b2.setPos(enemies[1].GetCenter());
                    b2.setBulletSize(Vector2f(17.0f, 17.0f));
                    b2.setMaxSpeed(300.0f);
                    b2.setCurrVelocity(enemyAimDirNorm * (b2.getMaxSpeed() * deltaTime));
                    ebullets.push_back(Bullet2(b2));
                    firingClock[1].restart();

            }

            if(enemyFireTime[2] > enemyFireLapse[2]){

                    enemyAimDirNorm = GetEnemyAim(player, enemies[2].GetCenter());

                    b2.setPos(enemies[2].GetCenter());
                    b2.setBulletSize(Vector2f(17.0f, 17.0f));
                    b2.setMaxSpeed(300.0f);
                    b2.setCurrVelocity(enemyAimDirNorm * (b2.getMaxSpeed() * deltaTime));
                    ebullets.push_back(Bullet2(b2));
                    firingClock[2].restart();

            }


            doorCollision(col, door);

            for(size_t j=0; j < enemies.size(); j++){

                        Collider col3 = enemies[j].GetCollider();
                        doorCollision(col3, door);
            }

            Collider colE1 =enemies[0].GetCollider();
            Collider colE2 =enemies[1].GetCollider();
            Collider colE3 =enemies[2].GetCollider();

                enemies[0].GetCollider().CheckCollision(colE2, 1.0f);
                enemies[0].GetCollider().CheckCollision(colE3, 1.0f);

                enemies[1].GetCollider().CheckCollision(colE1, 1.0f);
                enemies[1].GetCollider().CheckCollision(colE3, 1.0f);


        }

        std::cout<< fireLapse << std::endl;

        for(size_t j=0; j < bullets.size(); j++){

            bullets[j].fire();

            if(bullets[j].getPos().x < 50 || bullets[j].getPos().x > (window.getSize().x - 50.0f)
               || bullets[j].getPos().y < 50 || bullets[j].getPos().y > (window.getSize().y - 150.0f)){

                    bullets.erase(bullets.begin() + j);

               }
        Collider col2 = bullets[j].GetCollider();

        if(enemies[0].GetCollider().CheckCollision(col2, -1.0f)){
                enemies[0].setHealth(enemies[j].GetHealth() - playerDamage);
                if(enemies[0].GetHealth() <= 0){
                        enemies[j].setPosition(Vector2f(9999.0f, 9999.0f));
                        dead[0] = true;
                }
                else{
                    enemies[0].setColor(Color::Red);
                    vColor[0] = false;
                    c1.restart();
                    }
                bullets.erase(bullets.begin() + j);
                }
        if(enemies[1].GetCollider().CheckCollision(col2, -1.0f)){
                enemies[1].setHealth(enemies[1].GetHealth() - playerDamage);
                if(enemies[1].GetHealth() <= 0){
                        enemies[1].setPosition(Vector2f(9999.0f, 9999.0f));
                        dead[1] = true;
                }
                else{
                    enemies[1].setColor(Color::Red);
                    vColor[1] = false;
                    c1.restart();
                    }
                bullets.erase(bullets.begin() + j);
                }

        if(enemies[2].GetCollider().CheckCollision(col2, -1.0f)){
                enemies[2].setHealth(enemies[2].GetHealth() - playerDamage);
                if(enemies[2].GetHealth() <= 0){
                        enemies[2].setPosition(Vector2f(9999.0f, 9999.0f));
                        dead[2] = true;
                }
                else{
                    enemies[2].setColor(Color::Red);
                    vColor[2] = false;
                    c1.restart();
                    }
                bullets.erase(bullets.begin() + j);
                }

        }

        for(size_t j=0; j < ebullets.size(); j++){

                ebullets[j].fire();

                if(ebullets[j].getPos().x < 50 || ebullets[j].getPos().x > (window.getSize().x - 50.0f)
               || ebullets[j].getPos().y < 50 || ebullets[j].getPos().y > (window.getSize().y - 150.0f)){

                    ebullets.erase(ebullets.begin() + j);

               }

               Collider col4 = ebullets[j].GetCollider();
                if(player.GetCollider().CheckCollision(col4, -1.0f)){

                player.setHealth(player.GetHealth() - 3);

                if(player.GetHealth() <= 0){
                        playerDead = true;
                }
                else{
                    player.setColor(Color::Red);
                    pColor = false;
                    cc.restart();
                }
                ebullets.erase(ebullets.begin() + j);

            }
        }



        if(cc.getElapsedTime().asSeconds() > 0.15f && pColor == false){
                player.setColor(Color::White);
                pColor = true;
        }

        if(c1.getElapsedTime().asSeconds() > 0.15f && vColor[0] == false){
                enemies[0].setColor(Color(232, 247, 246));
                vColor[0] = true;
        }

        if(c1.getElapsedTime().asSeconds() > 0.15f && vColor[1] == false){
                enemies[1].setColor(Color(232, 247, 246));
                vColor[1] = true;
        }

        if(c1.getElapsedTime().asSeconds() > 0.15f && vColor[2] == false){
                enemies[2].setColor(Color(232, 247, 246));
                vColor[2] = true;
        }

        if(playerDead){

            if(timer){
                c2.restart();
                timer = false;
            }

            player.waitingUpdate(deltaTime, window);

            if(c2.getElapsedTime().asSeconds() > 1.0f){
                    int points;
                    points = calculateTimePointsDying(elapsedTime, 4, dead);
                    TotalPoints += points;
                    data.setPoints(TotalPoints);
                    data.setTime(TotalTime + elapsedTime);
                    data.grabarEnDisco();
            game = false;
            return 2;
            }
        }

        if(dead[0] && dead[1] && dead[2]){
            if(timer){
                c2.restart();
                timer = false;
            }

            player.waitingUpdate(deltaTime, window);

            if(c2.getElapsedTime().asSeconds() > 1.0f){
                    int points;
                    points = calculateTimePointsWinning(elapsedTime, 4, dead);
                    TotalPoints += points;
                    data.setPoints(TotalPoints);
                    data.setTime(TotalTime + elapsedTime);
                    data.grabarEnDisco();

            game = false;
            return 1;
            }
        }

        if(FirstCD){

            if(timer2){
                CD1.restart();
                timer2 = false;
            }

            float time = getCooldown(FirstAbility);

            float time2 = getTimer(FirstAbility);

            if(CD1.getElapsedTime().asSeconds() >  time2){

                returnStatus(FirstAbility, &playerDamage, &fireLapse, &mSpeed, &b1, &player);

            }

            if(CD1.getElapsedTime().asSeconds() > time){

                FirstCD = false;
                timer2 = true;

            }


        }

        if(SecondCD){

            if(timer3){
                CD2.restart();
                timer3 = false;
            }

            float time = getCooldown(SecondAbility);

            float time2 = getTimer(SecondAbility);

            if(CD2.getElapsedTime().asSeconds() >  time2){

                returnStatus(SecondAbility, &playerDamage, &fireLapse, &mSpeed, &b1, &player);

            }

            if(CD2.getElapsedTime().asSeconds() > time){

                SecondCD = false;
                timer3 = true;

            }

        }

        Text ready[2];
        Font font;

        font.loadFromFile("images/JustMyType.otf");

        ready[0].setFont(font);
        ready[0].setFillColor(Color::Green);
        ready[0].setString("READY");
        ready[0].setPosition(Vector2f(95.0f, 642.0f));
        ready[0].setCharacterSize(15);

        ready[1].setFont(font);
        ready[1].setFillColor(Color::Green);
        ready[1].setString("READY");
        ready[1].setPosition(Vector2f(678.0f, 642.0f));
        ready[1].setCharacterSize(15);

        ////////////////////////////////////////////////////////////////////////////
        ///////////////////////////////COLLISION////////////////////////////////////
        ////////////////////////////////////////////////////////////////////////////

        enemy.GetCollider().CheckCollision(col, 0.7f);
        wallCollision(col, wallL, wallR, wallD, wallU1, wallU2);
        for(size_t j=0; j < enemies.size(); j++){

                Collider col3 = enemies[j].GetCollider();
                wallCollision(col3, wallL, wallR, wallD, wallU1, wallU2);

        }

        ////////////////////////////////////////////////////////////////////////////
        /////////////////////////////////DRAW///////////////////////////////////////
        ////////////////////////////////////////////////////////////////////////////

        window.clear(Color::White);

        floorDraw(window, &textures[7]);


        for(size_t i=0; i < bullets.size(); i++){

                bullets[i].draw(window);


        }
        for(size_t j=0; j < ebullets.size(); j++){

                ebullets[j].draw(window);
        }

        for(size_t j=0; j < enemies.size(); j++){

            enemies[j].draw(window);

        }

        wallDraw(window, wallL, wallR, wallD, wallU1, wallU2);
        player.draw(window);
        if(go) door.draw(window);

        drawHUD(window, &textures[10], &textures[11]);

        drawLife(window, player.GetHealth());

        drawAbilities(window, &textures[data.getFirstAbility() + 12], &textures[data.getSecondAbility() + 12]);

        if(!FirstCD) window.draw(ready[0]);

        if(!SecondCD) window.draw(ready[1]);

        ////////////////////////////////////////////////////////////////////////////
        ////////////////////////////////////////////////////////////////////////////
        ////////////////////////////////////////////////////////////////////////////

        }

        ////////////////////////////////DISPLAY/////////////////////////////////////

        window.display();

        ////////////////////////////////////////////////////////////////////////////

    }

    return 1;
}


#endif // SCENEGAME4_H_INCLUDED
