#ifndef YWGO_H_INCLUDED
#define YWGO_H_INCLUDED
#include <SFML/Graphics.hpp>
#include <SFML/Audio.hpp>
#include <iostream>
#include <math.h>
#include <cstdlib>
#include <vector>
#include <cstring>
#include "menu.h"
#include "data.h"
#include "scoreboard.h"
using namespace sf;



int YouLose(RenderWindow &window){

    bool load = true;
    Font font;
    Event event;
    Text YouLoset, enter, space;
    String name;
    std::string sname;
    char savedname[11];
    Data data;
    data.leerEnDisco();
    Scoreboard score;
    RectangleShape backg;
    Texture texture;

    while(window.isOpen() && load){

        font.loadFromFile("images/JustMyType.otf");

        texture.loadFromFile("images/yl.png");

        backg.setPosition(Vector2f(0.0f, 0.0f));
        backg.setSize(Vector2f(800.0f, 700.0f));
        backg.setTexture(&texture);

        YouLoset.setFont(font);
        YouLoset.setFillColor(Color::White);
        YouLoset.setString("YOU LOSE!");
        YouLoset.setPosition(Vector2f(160.0f, 150.0f));
        YouLoset.setCharacterSize(150);

        space.setFont(font);
        space.setFillColor(Color::White);
        space.setString("Enter your name and press ENTER to continue...");
        space.setPosition(Vector2f(195.0f, 350.0f));
        space.setCharacterSize(30);


        enter.setFont(font);
        enter.setFillColor(Color::White);
        enter.setPosition(Vector2f(230.0f, 422.0f));
        enter.setCharacterSize(50);

        while(window.pollEvent(event)){

            if(event.type == event.Closed) window.close();

            if(event.type == event.TextEntered){
                if(event.text.unicode >= 32 && event.text.unicode <=126 && name.getSize() < 19)
                    name += (char)event.text.unicode;

                else if(event.text.unicode == 8 && name.getSize() > 0)
                    name.erase(name.getSize() - 1, name.getSize());

                enter.setString(name);
            }

            if(event.type == event.KeyReleased)
                if(event.key.code == Keyboard::Return){
                    sname = name.toAnsiString();
                    strcpy(savedname, sname.c_str());
                    score.Save(data, savedname);
                    score.grabarEnDisco();
                    load = false;
                }

        }

        window.draw(backg);
        window.draw(YouLoset);
        window.draw(space);
        window.draw(enter);
        window.display();

    }
    return 1;

}


int YouWin(RenderWindow &window){

    bool load = true;
    Font font;
    Event event;
    Text YouWint, enter, space;
    String name;
    std::string sname;
    char savedname[11];
    Data data;
    data.leerEnDisco();
    Scoreboard score;
    RectangleShape backg;
    Texture texture;

    while(window.isOpen() && load){

        font.loadFromFile("images/JustMyType.otf");

        texture.loadFromFile("images/yw.png");

        backg.setPosition(Vector2f(0.0f, 0.0f));
        backg.setSize(Vector2f(800.0f, 700.0f));
        backg.setTexture(&texture);

        YouWint.setFont(font);
        YouWint.setFillColor(Color::White);
        YouWint.setString("YOU WIN!");
        YouWint.setPosition(Vector2f(190.0f, 150.0f));
        YouWint.setCharacterSize(150);

        space.setFont(font);
        space.setFillColor(Color::White);
        space.setString("Enter your name and press ENTER to continue...");
        space.setPosition(Vector2f(195.0f, 350.0f));
        space.setCharacterSize(30);

        enter.setFont(font);
        enter.setFillColor(Color::White);
        enter.setPosition(Vector2f(230.0f, 422.0f));
        enter.setCharacterSize(50);


        while(window.pollEvent(event)){

            if(event.type == event.Closed) window.close();

            if(event.type == event.TextEntered){
                if(event.text.unicode >= 32 && event.text.unicode <=126 && name.getSize() < 19)
                    name += (char)event.text.unicode;

                else if(event.text.unicode == 8 && name.getSize() > 0)
                    name.erase(name.getSize() - 1, name.getSize());

                enter.setString(name);
            }



            if(event.type == event.KeyReleased)
                if(event.key.code == Keyboard::Return){
                    sname = name.toAnsiString();
                    strcpy(savedname, sname.c_str());
                    score.Save(data, savedname);
                    score.grabarEnDisco();
                    load = false;
                }

        }

        window.draw(backg);
        window.draw(YouWint);
        window.draw(space);
        window.draw(enter);
        window.display();
    }

    return 1;

}




#endif // YWGO_H_INCLUDED
