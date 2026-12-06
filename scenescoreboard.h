#ifndef SCENESCOREBOARD_H_INCLUDED
#define SCENESCOREBOARD_H_INCLUDED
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

bool one = true;

void scoreboardhud(RenderWindow& window){

        Text top, name, time, points;
        RectangleShape backg;
        Texture texture;
        Font font;

        texture.loadFromFile("images/scoreboard.png");
        font.loadFromFile("images/JustMyType.otf");

        backg.setPosition(Vector2f(0.0f, 0.0f));
        backg.setSize(Vector2f(800.0f, 700.0f));
        backg.setTexture(&texture);

        top.setFont(font);
        top.setString("TOP 5 SCORES");
        top.setFillColor(Color::White);
        top.setCharacterSize(70);
        top.setPosition(Vector2f(245.0f, 50.0f));

        name.setFont(font);
        name.setString("PLAYER");
        name.setFillColor(Color::White);
        name.setCharacterSize(40);
        name.setPosition(Vector2f(355.0f, 133.0f));

        time.setFont(font);
        time.setString("TIME");
        time.setFillColor(Color::White);
        time.setCharacterSize(40);
        time.setPosition(Vector2f(148.0f, 133.0f));

        points.setFont(font);
        points.setString("POINTS");
        points.setFillColor(Color::White);
        points.setCharacterSize(40);
        points.setPosition(Vector2f(580.0f, 133.0f));


        window.draw(backg);
        window.draw(top);
        window.draw(name);
        window.draw(points);
        window.draw(time);

}

int *searchTop5(){

    Scoreboard scores;
    int c = 0;
    int Top5[5], aux = 0, TopPos[5], temp = 0, *Pos;

    for(int i = 0; i < 5; i++){
        Top5[i] = 0;
        TopPos[i] = 0;
    }

    while(scores.leerEnDisco(c)){
        if(scores.getPoints() >= Top5[0]){
            aux = Top5[0];
            temp = TopPos[0];
            Top5[0] = scores.getPoints();
            TopPos[0] = c;
            Top5[4] = Top5[3];
            TopPos[4] = TopPos[3];
            Top5[3] = Top5[2];
            TopPos[3] = TopPos[2];
            Top5[2] = Top5[1];
            TopPos[2] = TopPos[1];
            Top5[1] = aux;
            TopPos[1] = temp;
        }
        else if(scores.getPoints() >= Top5[1] && scores.getPoints()< Top5[0]){
            aux = Top5[1];
            temp = TopPos[1];
            Top5[1] = scores.getPoints();
            TopPos[1] = c;
            Top5[4] = Top5[3];
            TopPos[4] = TopPos[3];
            Top5[3] = Top5[2];
            TopPos[3] = TopPos[2];
            Top5[2] = aux;
            TopPos[2] = temp;
        }
        else if(scores.getPoints() >= Top5[2] && scores.getPoints()< Top5[1]){
            aux = Top5[2];
            temp = TopPos[2];
            Top5[2] = scores.getPoints();
            TopPos[2] = c;
            Top5[4] = Top5[3];
            TopPos[4] = TopPos[3];
            Top5[3] = aux;
            TopPos[3] = temp;
        }
        else if(scores.getPoints() >= Top5[3] && scores.getPoints()< Top5[2]){
            aux = Top5[3];
            temp = TopPos[3];
            Top5[3] = scores.getPoints();
            TopPos[3] = c;
            Top5[4] = aux;
            TopPos[4] = temp;
        }
        else if(scores.getPoints() >= Top5[4] && scores.getPoints()< Top5[3]){
            Top5[4] = scores.getPoints();
            TopPos[4] = c;
        }

        c++;
    }

    Pos[0] = TopPos[0];
    Pos[1] = TopPos[1];
    Pos[2] = TopPos[2];
    Pos[3] = TopPos[3];
    Pos[4] = TopPos[4];

    ///std::cout << Pos[1] << std::endl;

    return Pos;
}

void showScores(RenderWindow &window){

    Text players[5], times[5], points[5], space;
    Font font;
    int *TopPos;
    static int pos1, pos2 ,pos3, pos4, pos5;

    while(one){
        TopPos = searchTop5();


        pos1 = TopPos[0];
        pos2 = TopPos[1];
        pos3 = TopPos[2];
        pos4 = TopPos[3];
        pos5 = TopPos[4];

        one = false;
    }

    Scoreboard score1, score2, score3, score4, score5;
    score1.leerEnDisco(pos1);
    score2.leerEnDisco(pos2);
    score3.leerEnDisco(pos3);
    score4.leerEnDisco(pos4);
    score5.leerEnDisco(pos5);



    font.loadFromFile("images/JustMyType.otf");

    ///RANK 1



    times[0].setFont(font);
    times[0].setString(std::to_string(score1.getTime()));
    times[0].setFillColor(Color::Black);
    times[0].setCharacterSize(40);
    times[0].setPosition(Vector2f(100.0f, 183.0f));
    window.draw(times[0]);

    players[0].setFont(font);
    players[0].setString(score1.getName());
    players[0].setFillColor(Color::Black);
    players[0].setCharacterSize(40);
    players[0].setPosition(Vector2f(285.0f, 183.0f));
    window.draw(players[0]);

    points[0].setFont(font);
    points[0].setString(std::to_string(score1.getPoints()));
    points[0].setFillColor(Color::Black);
    points[0].setCharacterSize(40);
    points[0].setPosition(Vector2f(550.0f, 183.0f));
    window.draw(points[0]);

    ///RANK 2

    times[1].setFont(font);
    times[1].setString(std::to_string(score2.getTime()));
    times[1].setFillColor(Color::Black);
    times[1].setCharacterSize(40);
    times[1].setPosition(Vector2f(100.0f, 236.0f));
    window.draw(times[1]);

    players[1].setFont(font);
    players[1].setString(score2.getName());
    players[1].setFillColor(Color::Black);
    players[1].setCharacterSize(40);
    players[1].setPosition(Vector2f(285.0f, 236.0f));
    window.draw(players[1]);

    points[1].setFont(font);
    points[1].setString(std::to_string(score2.getPoints()));
    points[1].setFillColor(Color::Black);
    points[1].setCharacterSize(40);
    points[1].setPosition(Vector2f(550.0f, 236.0f));
    window.draw(points[1]);

    ///RANK 3

    times[2].setFont(font);
    times[2].setString(std::to_string(score3.getTime()));
    times[2].setFillColor(Color::Black);
    times[2].setCharacterSize(40);
    times[2].setPosition(Vector2f(100.0f, 289.0f));
    window.draw(times[2]);

    players[2].setFont(font);
    players[2].setString(score3.getName());
    players[2].setFillColor(Color::Black);
    players[2].setCharacterSize(40);
    players[2].setPosition(Vector2f(285.0f, 289.0f));
    window.draw(players[2]);

    points[2].setFont(font);
    points[2].setString(std::to_string(score3.getPoints()));
    points[2].setFillColor(Color::Black);
    points[2].setCharacterSize(40);
    points[2].setPosition(Vector2f(550.0f, 289.0f));
    window.draw(points[2]);

    ///RANK 4

    times[3].setFont(font);
    times[3].setString(std::to_string(score4.getTime()));
    times[3].setFillColor(Color::Black);
    times[3].setCharacterSize(40);
    times[3].setPosition(Vector2f(100.0f, 342.0f));
    window.draw(times[3]);

    players[3].setFont(font);
    players[3].setString(score4.getName());
    players[3].setFillColor(Color::Black);
    players[3].setCharacterSize(40);
    players[3].setPosition(Vector2f(285.0f, 342.0f));
    window.draw(players[3]);

    points[3].setFont(font);
    points[3].setString(std::to_string(score4.getPoints()));
    points[3].setFillColor(Color::Black);
    points[3].setCharacterSize(40);
    points[3].setPosition(Vector2f(550.0f, 342.0f));
    window.draw(points[3]);

    ///RANK 5

    times[4].setFont(font);
    times[4].setString(std::to_string(score5.getTime()));
    times[4].setFillColor(Color::Black);
    times[4].setCharacterSize(40);
    times[4].setPosition(Vector2f(100.0f, 395.0f));
    window.draw(times[4]);

    players[4].setFont(font);
    players[4].setString(score5.getName());
    players[4].setFillColor(Color::Black);
    players[4].setCharacterSize(40);
    players[4].setPosition(Vector2f(285.0f, 395.0f));
    window.draw(players[4]);

    points[4].setFont(font);
    points[4].setString(std::to_string(score5.getPoints()));
    points[4].setFillColor(Color::Black);
    points[4].setCharacterSize(40);
    points[4].setPosition(Vector2f(550.0f, 395.0f));
    window.draw(points[4]);

    space.setFont(font);
    space.setString("Press SPACE to continue...");
    space.setFillColor(Color::Black);
    space.setCharacterSize(30);
    space.setPosition(Vector2f(288.0f, 485.0f));
    window.draw(space);

}


int scoreboard(RenderWindow &window){

    bool closed = false;
    Event event;
    int *Top5;


    while(window.isOpen() && !closed){


        scoreboardhud(window);
        showScores(window);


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




#endif // SCENESCOREBOARD_H_INCLUDED
