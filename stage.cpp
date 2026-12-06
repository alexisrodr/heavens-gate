#include <SFML/Graphics.hpp>
#include <SFML/Audio.hpp>
#include <iostream>
#include <math.h>
#include <cstdlib>
#include <vector>
#include "animation.h"
#include "player.h"
#include "platform.h"
#include "bullet.h"
using namespace sf;


void setWall(RenderWindow window){

    RectangleShape wall[4];

    wall[0].setFillColor(Color::Black);
    wall[0].setSize(Vector2f(50.0f, 1200.0f));
    wall[0].setPosition(Vector2f(0.0f, 0.0f));
    window.draw(wall[0]);


}
