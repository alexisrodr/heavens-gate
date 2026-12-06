#ifndef SCENEGAME_H_INCLUDED
#define SCENEGAME_H_INCLUDED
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
#include "stage.h"
#include "enemy.h"
#include "extras.h"
#include "points.h"
#include "data.h"

int juego(RenderWindow &window)
{

        /// TEXTURES///
        Texture textures[23];
        loadTextures(textures);

        /// BULLETS///
        Bullet b1(&textures[5]);
        Bullet b2(&textures[6]);

        /// PLAYER///
        Player player(&textures[0], Vector2u(3, 4), 0.3f);

        /// ENEMIES///
        Enemy enemy(&textures[21], Vector2u(3, 4), 0.3f);

        /// CLOCKS///
        Clock clock[3], firingClock[5], c1, c2, cc;

        /// STAGE///
        Platform wallL(&textures[9], Vector2f(50.0f, 600.0f), Vector2f(25.0f, 300.0f));
        Platform wallR(&textures[8], Vector2f(50.0f, 600.0f), Vector2f(775.0f, 300.0f));
        Platform wallD(&textures[3], Vector2f(700.0f, 50.0f), Vector2f(400.0f, 575.0f));
        Platform wallU1(&textures[2], Vector2f(300.0f, 50.0f), Vector2f(200.0f, 25.0f));
        Platform wallU2(&textures[2], Vector2f(300.0f, 50.0f), Vector2f(600.0f, 25.0f));
        Platform door(&textures[4], Vector2f(100.0f, 10.0f), Vector2f(400.0f, 45.0f));

        /// INIT///
        bool game = false, clocks, vColor[5], dead[5], playerDead = false, timer = true;
        bool init = true, pColor = true;
        bool ready[5], ready2[5];
        Event event;
        setVectorFalse(ready, 5);
        setVectorFalse(ready2, 5);
        setVectorFalse(dead, 5);

        /// VECTORES///
        std::vector<Bullet> bullets;
        std::vector<Bullet> ebullets;
        std::vector<Enemy> enemies;

        /// MOUSE///
        Vector2f aimDirNorm, enemyAimDirNorm;

        /// VALUES///
        float enemyFireLapse[5];
        float deltaTime = 0.0f;
        float mSpeed = 200.0f;
        float fireTime, enemyFireTime[5];
        float fireLapse = 0.6f;
        bool go = false;

        /// COLLIDERS///
        Collider col = player.GetCollider();

        /// DATA///
        float elapsedTime = 0;
        Data data;

        while (window.isOpen() && (game || init))
        {

                if (init && !game)
                {
                        player.init(mSpeed, 100);
                        setVectorTrue(vColor, 5);
                        for (int i = 0; i < 5; i++)
                                enemies.push_back(Enemy(enemy));
                        for (int i = 0; i < 5; i++)
                                enemies[i].setColor(Color::Yellow);
                        enemies[0].init(50.0f, 70, Vector2f(400, 0));
                        enemies[1].init(50.0f, 70, Vector2f(400, -70));
                        enemies[2].init(50.0f, 70, Vector2f(400, -140));
                        enemies[3].init(50.0f, 70, Vector2f(400, -210));
                        enemies[4].init(50.0f, 70, Vector2f(400, -280));
                        restartClocks(clock, 3);
                        game = clocks = true;
                        init = false;
                }

                if (game && !init)
                {

                        enemyFireLapse[0] = RandomFloat(1.5f, 2.1f);
                        enemyFireLapse[1] = RandomFloat(1.5f, 2.1f);
                        enemyFireLapse[2] = RandomFloat(1.5f, 2.1f);
                        enemyFireLapse[3] = RandomFloat(1.5f, 2.1f);
                        enemyFireLapse[4] = RandomFloat(1.5f, 2.1f);
                        deltaTime = clock[0].restart().asSeconds();
                        fireTime = clock[1].getElapsedTime().asSeconds();
                        elapsedTime = clock[2].getElapsedTime().asSeconds();
                        enemyFireTime[0] = firingClock[0].getElapsedTime().asSeconds();
                        enemyFireTime[1] = firingClock[1].getElapsedTime().asSeconds();
                        enemyFireTime[2] = firingClock[2].getElapsedTime().asSeconds();
                        enemyFireTime[3] = firingClock[3].getElapsedTime().asSeconds();
                        enemyFireTime[4] = firingClock[4].getElapsedTime().asSeconds();

                        /////////////////////////////////MOUSE//////////////////////////////////////

                        aimDirNorm = GetPlayerAim(window, player);

                        ////////////////////////////////EVENTS//////////////////////////////////////

                        Events(event, window);

                        ////////////////////////////////UPDATE//////////////////////////////////////

                        if (!go)
                        {

                                player.waitingUpdate(deltaTime, window);

                                for (size_t j = 0; j < enemies.size(); j++)
                                        ready[j] = enemies[j].posMidScreen(deltaTime, window);

                                if (ready[0])
                                        ready2[0] = enemies[0].posSides(deltaTime, window, false, 200.0f);

                                if (ready[1])
                                        ready2[1] = enemies[1].posSides(deltaTime, window, false, 300.0f);

                                if (ready[2])
                                        ready2[2] = enemies[2].posSides(deltaTime, window, true, 600.0f);

                                if (ready[3])
                                        ready2[3] = enemies[3].posSides(deltaTime, window, true, 500.0f);

                                if (ready2[0] && ready2[1] && ready2[2] && ready2[3])
                                        go = true;
                        }

                        if (go)
                        {

                                for (size_t j = 0; j < enemies.size(); j++)
                                        enemies[j].update(deltaTime, window);

                                player.update(deltaTime, window);

                                if (Mouse::isButtonPressed(Mouse::Left) && fireTime > fireLapse)
                                {

                                        b1.setPos(player.GetCenter());
                                        b1.setCurrVelocity(aimDirNorm * (b1.getMaxSpeed() * deltaTime));
                                        bullets.push_back(Bullet(b1));
                                        clock[1].restart();
                                }

                                if (enemyFireTime[0] > enemyFireLapse[0])
                                {

                                        enemyAimDirNorm = GetEnemyAim(player, enemies[0].GetCenter());

                                        b2.setPos(enemies[0].GetCenter());
                                        b2.setBulletSize(Vector2f(17.0f, 17.0f));
                                        b2.setCurrVelocity(enemyAimDirNorm * (b2.getMaxSpeed() * deltaTime));
                                        ebullets.push_back(Bullet(b2));
                                        firingClock[0].restart();
                                }

                                if (enemyFireTime[1] > enemyFireLapse[1])
                                {

                                        enemyAimDirNorm = GetEnemyAim(player, enemies[1].GetCenter());

                                        b2.setPos(enemies[1].GetCenter());
                                        b2.setBulletSize(Vector2f(17.0f, 17.0f));
                                        b2.setCurrVelocity(enemyAimDirNorm * (b2.getMaxSpeed() * deltaTime));
                                        ebullets.push_back(Bullet(b2));
                                        firingClock[1].restart();
                                }

                                if (enemyFireTime[2] > enemyFireLapse[2])
                                {

                                        enemyAimDirNorm = GetEnemyAim(player, enemies[2].GetCenter());

                                        b2.setPos(enemies[2].GetCenter());
                                        b2.setBulletSize(Vector2f(17.0f, 17.0f));
                                        b2.setCurrVelocity(enemyAimDirNorm * (b2.getMaxSpeed() * deltaTime));
                                        ebullets.push_back(Bullet(b2));
                                        firingClock[2].restart();
                                }

                                if (enemyFireTime[3] > enemyFireLapse[3])
                                {

                                        enemyAimDirNorm = GetEnemyAim(player, enemies[3].GetCenter());

                                        b2.setPos(enemies[3].GetCenter());
                                        b2.setBulletSize(Vector2f(17.0f, 17.0f));
                                        b2.setCurrVelocity(enemyAimDirNorm * (b2.getMaxSpeed() * deltaTime));
                                        ebullets.push_back(Bullet(b2));
                                        firingClock[3].restart();
                                }

                                if (enemyFireTime[4] > enemyFireLapse[4])
                                {

                                        enemyAimDirNorm = GetEnemyAim(player, enemies[4].GetCenter());

                                        b2.setPos(enemies[4].GetCenter());
                                        b2.setBulletSize(Vector2f(17.0f, 17.0f));
                                        b2.setCurrVelocity(enemyAimDirNorm * (b2.getMaxSpeed() * deltaTime));
                                        ebullets.push_back(Bullet(b2));
                                        firingClock[4].restart();
                                }

                                doorCollision(col, door);

                                for (size_t j = 0; j < enemies.size(); j++)
                                {

                                        Collider col3 = enemies[j].GetCollider();
                                        doorCollision(col3, door);
                                }

                                /// enemy collider///
                                Collider colE1 = enemies[0].GetCollider();
                                Collider colE2 = enemies[1].GetCollider();
                                Collider colE3 = enemies[2].GetCollider();
                                Collider colE4 = enemies[3].GetCollider();
                                Collider colE5 = enemies[4].GetCollider();

                                enemies[0].GetCollider().CheckCollision(colE2, 1.0f);
                                enemies[0].GetCollider().CheckCollision(colE3, 1.0f);
                                enemies[0].GetCollider().CheckCollision(colE4, 1.0f);
                                enemies[0].GetCollider().CheckCollision(colE5, 1.0f);

                                enemies[1].GetCollider().CheckCollision(colE1, 1.0f);
                                enemies[1].GetCollider().CheckCollision(colE3, 1.0f);
                                enemies[1].GetCollider().CheckCollision(colE4, 1.0f);
                                enemies[1].GetCollider().CheckCollision(colE5, 1.0f);

                                enemies[2].GetCollider().CheckCollision(colE2, 1.0f);
                                enemies[2].GetCollider().CheckCollision(colE1, 1.0f);
                                enemies[2].GetCollider().CheckCollision(colE4, 1.0f);
                                enemies[2].GetCollider().CheckCollision(colE5, 1.0f);

                                enemies[3].GetCollider().CheckCollision(colE2, 1.0f);
                                enemies[3].GetCollider().CheckCollision(colE3, 1.0f);
                                enemies[3].GetCollider().CheckCollision(colE1, 1.0f);
                                enemies[3].GetCollider().CheckCollision(colE5, 1.0f);
                        }

                        for (size_t j = 0; j < bullets.size();)
                        {

                                bullets[j].fire();
                                bool bulletDestroyed = false;

                                if (bullets[j].getPos().x < 50 || bullets[j].getPos().x > (window.getSize().x - 50.0f) || bullets[j].getPos().y < 50 || bullets[j].getPos().y > (window.getSize().y - 150.0f))
                                {

                                        bulletDestroyed = true;
                                }
                                else
                                {
                                        Collider col2 = bullets[j].GetCollider();

                                        for (int k = 0; k < 5; k++)
                                        {
                                                if (enemies[k].GetCollider().CheckCollision(col2, -1.0f))
                                                {
                                                        enemies[k].setHealth(enemies[k].GetHealth() - 10);
                                                        if (enemies[k].GetHealth() <= 0)
                                                        {
                                                                enemies[k].setPosition(Vector2f(9999.0f, 9999.0f));
                                                                dead[k] = true;
                                                        }
                                                        else
                                                        {
                                                                enemies[k].setColor(Color::Red);
                                                                vColor[k] = false;
                                                                c1.restart();
                                                        }
                                                        bulletDestroyed = true;
                                                        break;
                                                }
                                        }
                                }

                                if (bulletDestroyed)
                                {
                                        bullets.erase(bullets.begin() + j);
                                }
                                else
                                {
                                        j++;
                                }
                        }

                        for (size_t j = 0; j < ebullets.size();)
                        {

                                ebullets[j].fire();
                                bool ebulletDestroyed = false;

                                if (ebullets[j].getPos().x < 50 || ebullets[j].getPos().x > (window.getSize().x - 50.0f) || ebullets[j].getPos().y < 50 || ebullets[j].getPos().y > (window.getSize().y - 150.0f))
                                {

                                        ebulletDestroyed = true;
                                }
                                else
                                {
                                        Collider col4 = ebullets[j].GetCollider();
                                        if (player.GetCollider().CheckCollision(col4, -1.0f))
                                        {

                                                player.setHealth(player.GetHealth() - 10);
                                                if (player.GetHealth() <= 0)
                                                {
                                                        playerDead = true;
                                                }
                                                else
                                                {
                                                        player.setColor(Color::Red);
                                                        pColor = false;
                                                        cc.restart();
                                                }
                                                ebulletDestroyed = true;
                                        }
                                }

                                if (ebulletDestroyed)
                                {
                                        ebullets.erase(ebullets.begin() + j);
                                }
                                else
                                {
                                        j++;
                                }
                        }

                        if (cc.getElapsedTime().asSeconds() > 0.15f && pColor == false)
                        {
                                player.setColor(Color::White);
                                pColor = true;
                        }

                        if (c1.getElapsedTime().asSeconds() > 0.15f && vColor[0] == false)
                        {
                                enemies[0].setColor(Color::Yellow);
                                vColor[0] = true;
                        }

                        if (c1.getElapsedTime().asSeconds() > 0.15f && vColor[1] == false)
                        {
                                enemies[1].setColor(Color::Yellow);
                                vColor[1] = true;
                        }

                        if (c1.getElapsedTime().asSeconds() > 0.15f && vColor[2] == false)
                        {
                                enemies[2].setColor(Color::Yellow);
                                vColor[2] = true;
                        }

                        if (c1.getElapsedTime().asSeconds() > 0.15f && vColor[3] == false)
                        {
                                enemies[3].setColor(Color::Yellow);
                                vColor[3] = true;
                        }

                        if (c1.getElapsedTime().asSeconds() > 0.15f && vColor[4] == false)
                        {
                                enemies[4].setColor(Color::Yellow);
                                vColor[4] = true;
                        }

                        if (playerDead)
                        {
                                if (timer)
                                {
                                        c2.restart();
                                        timer = false;
                                }

                                player.waitingUpdate(deltaTime, window);

                                if (c2.getElapsedTime().asSeconds() > 1.0f)
                                {

                                        int points;
                                        points = calculateTimePointsDying(elapsedTime, 1, dead);
                                        data.setTime(elapsedTime);
                                        data.setPoints(points);
                                        data.grabarEnDisco();
                                        game = false;
                                        return 2;
                                }
                        }

                        if (dead[0] && dead[1] && dead[2] && dead[3] && dead[4])
                        {
                                if (timer)
                                {
                                        c2.restart();
                                        timer = false;
                                }

                                player.waitingUpdate(deltaTime, window);

                                if (c2.getElapsedTime().asSeconds() > 1.0f)
                                {

                                        int points;
                                        points = calculateTimePointsWinning(elapsedTime, 1, dead);
                                        data.setTime(elapsedTime);
                                        data.setPoints(points);
                                        data.grabarEnDisco();
                                        game = false;
                                        return 1;
                                }
                        }
                        ////////////////////////////////////////////////////////////////////////////
                        ///////////////////////////////COLLISION////////////////////////////////////
                        ////////////////////////////////////////////////////////////////////////////

                        enemy.GetCollider().CheckCollision(col, 0.7f);
                        wallCollision(col, wallL, wallR, wallD, wallU1, wallU2);
                        for (size_t j = 0; j < enemies.size(); j++)
                        {

                                Collider col3 = enemies[j].GetCollider();
                                wallCollision(col3, wallL, wallR, wallD, wallU1, wallU2);
                        }

                        ////////////////////////////////////////////////////////////////////////////
                        /////////////////////////////////DRAW///////////////////////////////////////
                        ////////////////////////////////////////////////////////////////////////////

                        window.clear(Color::White);

                        floorDraw(window, &textures[7]);

                        for (size_t i = 0; i < bullets.size(); i++)
                        {

                                bullets[i].draw(window);
                        }
                        for (size_t j = 0; j < ebullets.size(); j++)
                        {

                                ebullets[j].draw(window);
                        }

                        for (size_t j = 0; j < enemies.size(); j++)
                        {

                                enemies[j].draw(window);
                        }

                        wallDraw(window, wallL, wallR, wallD, wallU1, wallU2);
                        player.draw(window);
                        if (go)
                                door.draw(window);

                        drawHUD(window, &textures[10], &textures[11]);

                        drawLife(window, player.GetHealth());

                        drawAbilities(window, &textures[19], &textures[19]);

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

#endif // SCENEGAME_H_INCLUDED
