#ifndef TEXTURES_H_INCLUDED
#define TEXTURES_H_INCLUDED
#include <SFML/Graphics.hpp>
#include <iostream>
#include <cstdlib>
using namespace sf;

void loadTextures(Texture vTexture[]){

    vTexture[0].loadFromFile("images/devil_knight.png");
    vTexture[0].setSmooth(true);
    vTexture[0].setRepeated(true);

    vTexture[1].loadFromFile("images/enemy.png");
    vTexture[1].setSmooth(true);
    vTexture[1].setRepeated(true);

    vTexture[2].loadFromFile("images/wallU.png");
    vTexture[2].setSmooth(true);

    vTexture[3].loadFromFile("images/wallD.png");
    vTexture[3].setSmooth(true);

    vTexture[4].loadFromFile("images/door.png");
    vTexture[4].setSmooth(true);

    vTexture[5].loadFromFile("images/fire.png");
    vTexture[5].setSmooth(true);
    vTexture[5].setRepeated(true);

    vTexture[6].loadFromFile("images/enemyfire.png");
    vTexture[6].setSmooth(true);
    vTexture[6].setRepeated(true);

    vTexture[7].loadFromFile("images/floor.png");
    vTexture[7].setSmooth(true);
    vTexture[7].setRepeated(true);

    vTexture[8].loadFromFile("images/wallR.png");
    vTexture[8].setSmooth(true);
    vTexture[8].setRepeated(true);

    vTexture[9].loadFromFile("images/wallL.png");
    vTexture[9].setSmooth(true);
    vTexture[9].setRepeated(true);

    vTexture[10].loadFromFile("images/hud-bars.png");
    vTexture[10].setSmooth(true);
    vTexture[10].setRepeated(true);

    vTexture[11].loadFromFile("images/hud-abilities.png");
    vTexture[11].setSmooth(true);
    vTexture[11].setRepeated(true);

    vTexture[12].loadFromFile("images/healing.png");
    vTexture[12].setSmooth(true);
    vTexture[12].setRepeated(true);

    vTexture[13].loadFromFile("images/shield.png");
    vTexture[13].setSmooth(true);
    vTexture[13].setRepeated(true);

    vTexture[14].loadFromFile("images/doubledamage.png");
    vTexture[14].setSmooth(true);
    vTexture[14].setRepeated(true);

    vTexture[15].loadFromFile("images/speed.png");
    vTexture[15].setSmooth(true);
    vTexture[15].setRepeated(true);

    vTexture[16].loadFromFile("images/supershot.png");
    vTexture[16].setSmooth(true);
    vTexture[16].setRepeated(true);

    vTexture[17].loadFromFile("images/atkspeed.png");
    vTexture[17].setSmooth(true);
    vTexture[17].setRepeated(true);

    vTexture[18].loadFromFile("images/bomb.png");
    vTexture[18].setSmooth(true);
    vTexture[18].setRepeated(true);

    vTexture[19].loadFromFile("images/none.png");
    vTexture[19].setSmooth(true);
    vTexture[19].setRepeated(true);

    vTexture[20].loadFromFile("images/enemyfire2.png");
    vTexture[20].setSmooth(true);
    vTexture[20].setRepeated(true);

    vTexture[21].loadFromFile("images/enemy2.png");
    vTexture[21].setSmooth(true);
    vTexture[21].setRepeated(true);

    vTexture[22].loadFromFile("images/enemyfire3.png");
    vTexture[22].setSmooth(true);
    vTexture[22].setRepeated(true);

    vTexture[23].loadFromFile("images/HowToPlay.png");
    vTexture[23].setSmooth(true);
    vTexture[23].setRepeated(true);

}


#endif // TEXTURES_H_INCLUDED
