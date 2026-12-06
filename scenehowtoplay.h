#ifndef SCENEHOWTOPLAY_H_INCLUDED
#define SCENEHOWTOPLAY_H_INCLUDED
#include <SFML/Graphics.hpp>
#include <SFML/Audio.hpp>
#include <iostream>
#include <math.h>
#include <cstdlib>
#include <vector>
#include <cstring>
#include "data.h"
#include "scoreboard.h"
using namespace sf;


void HowToPlayHUD(RenderWindow& window){

        Text top;
        RectangleShape backg;
        Texture texture;
        Font font;

        texture.loadFromFile("images/HowToPlay.png");
        font.loadFromFile("images/JustMyType.otf");

        backg.setPosition(Vector2f(0.0f, 0.0f));
        backg.setSize(Vector2f(800.0f, 700.0f));
        backg.setTexture(&texture);

        top.setFont(font);
        top.setString("Press SPACE to continue...");
        top.setFillColor(Color::Black);
        top.setCharacterSize(20);
        top.setPosition(Vector2f(8.0f, 10.0f));

        window.draw(backg);
        window.draw(top);


}

int HowToPlay(RenderWindow &window){

    bool closed = false;
    Event event;


    while(window.isOpen() && !closed){

        HowToPlayHUD(window);
        ///showScores(window);



        while(window.pollEvent(event)){

            if(event.type == event.Closed) window.close();
            if(event.type == event.KeyReleased)
                if(event.key.code == Keyboard::Space)
                    closed = true;

        }


        window.display();

    }



    return 1;
}





#endif // SCENEHOWTOPLAY_H_INCLUDED
