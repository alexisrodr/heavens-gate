#ifndef SCENELOADING_H_INCLUDED
#define SCENELOADING_H_INCLUDED
#include <SFML/Graphics.hpp>
#include <SFML/Audio.hpp>
#include <iostream>
#include <math.h>
#include <cstdlib>
#include <vector>
using namespace sf;

void loadingScreen(RenderWindow& window){

    Font font;
    font.loadFromFile("images/JustMyType.otf");
    Text loading;

    loading.setFont(font);
    loading.setFillColor(Color::White);
    loading.setString("Loading game");
    loading.setPosition(Vector2f(250.0f, 300.0f));
    loading.setCharacterSize(70);


    window.clear(Color::Black);
    window.draw(loading);

}

void loadingScreen2(RenderWindow& window){

    Font font;
    font.loadFromFile("images/JustMyType.otf");
    Text loading;

    loading.setFont(font);
    loading.setFillColor(Color::White);
    loading.setString("Loading game.");
    loading.setPosition(Vector2f(250.0f, 300.0f));
    loading.setCharacterSize(70);


    window.clear(Color::Black);
    window.draw(loading);

}

void loadingScreen3(RenderWindow& window){

    Font font;
    font.loadFromFile("images/JustMyType.otf");
    Text loading;

    loading.setFont(font);
    loading.setFillColor(Color::White);
    loading.setString("Loading game..");
    loading.setPosition(Vector2f(250.0f, 300.0f));
    loading.setCharacterSize(70);


    window.clear(Color::Black);
    window.draw(loading);

}

void loadingScreen4(RenderWindow& window){

    Font font;
    font.loadFromFile("images/JustMyType.otf");
    Text loading;

    loading.setFont(font);
    loading.setFillColor(Color::White);
    loading.setString("Loading game...");
    loading.setPosition(Vector2f(250.0f, 300.0f));
    loading.setCharacterSize(70);


    window.clear(Color::Black);
    window.draw(loading);

}

int loading(RenderWindow &window){

    bool load = true;
    Clock c1;

    while(window.isOpen() && load){

        float time = c1.getElapsedTime().asSeconds();
        if(time < 0.8) loadingScreen(window);
        if(time > 0.8 && time < 1.6) loadingScreen2(window);
        if(time > 1.6 && time < 2.2) loadingScreen3(window);
        if(time > 2.2 && time < 2.8) loadingScreen4(window);
        if(time > 3.0f) load = false;

        window.display();
    }
    return 1;



}

#endif // SCENELOADING_H_INCLUDED
