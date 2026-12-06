#ifndef HUD_H_INCLUDED
#define HUD_H_INCLUDED
#include <SFML/Graphics.hpp>
#include <SFML/Audio.hpp>
#include <iostream>
using namespace sf;

void drawHUD(RenderWindow& window, Texture* tlifebar, Texture* tabilities){

    RectangleShape slifebar, black, sabilities[2];
    Texture hud;
    Font font;
    Text zero, hundred, health, textab[2];

    hud.loadFromFile("images/hud.png");

    black.setSize(Vector2f(800.0f, 100.0f));
    black.setPosition(Vector2f(0.0f, 600.0f));
    black.setFillColor(Color::White);
    black.setTexture(&hud);

    slifebar.setSize(Vector2f(211.0f, 22.0f));
    slifebar.setPosition(Vector2f(294.5f, 650.0f));
    slifebar.setFillColor(Color::White);
    slifebar.setTexture(tlifebar);

    sabilities[0].setSize(Vector2f(42.0f, 42.0f));
    sabilities[0].setPosition(Vector2f(126.25f, 630.0f));
    sabilities[0].setFillColor(Color::White);
    sabilities[0].setTexture(tabilities);

    sabilities[1].setSize(Vector2f(42.0f, 42.0f));
    sabilities[1].setPosition(Vector2f(631.75f, 630.0f));
    sabilities[1].setFillColor(Color::White);
    sabilities[1].setTexture(tabilities);

    font.loadFromFile("images/JustMyType.otf");

    zero.setFont(font);
    zero.setFillColor(Color::White);
    zero.setString("0");
    zero.setPosition(Vector2f(293.0f, 634.0f));
    zero.setCharacterSize(15);

    hundred.setFont(font);
    hundred.setFillColor(Color::White);
    hundred.setString("100");
    hundred.setPosition(Vector2f(498.5f, 634.0f));
    hundred.setCharacterSize(15);

    health.setFont(font);
    health.setFillColor(Color::White);
    health.setString("~ LIFE ~");
    health.setPosition(Vector2f(385.0f, 634.0f));
    health.setCharacterSize(15);

    textab[0].setFont(font);
    textab[0].setFillColor(Color::White);
    textab[0].setString("Q");
    textab[0].setPosition(Vector2f(145.25f, 613.0f));
    textab[0].setCharacterSize(15);

    textab[1].setFont(font);
    textab[1].setFillColor(Color::White);
    textab[1].setString("E");
    textab[1].setPosition(Vector2f(650.25f, 613.0f));
    textab[1].setCharacterSize(15);

    window.draw(black);
    window.draw(slifebar);
    for(int i = 0; i < 2; i++) window.draw(sabilities[i]);
    for(int i = 0; i < 2; i++) window.draw(textab[i]);
    window.draw(zero);
    window.draw(hundred);
    window.draw(health);

}

void drawLife(RenderWindow& window, int health){

    RectangleShape life[10];

    life[0].setSize(Vector2f(20.0f, 20.0f));
    life[0].setPosition(Vector2f(295.5f, 651.0f));
    life[0].setFillColor(Color::Red);

    life[1].setSize(Vector2f(20.0f, 20.0f));
    life[1].setPosition(Vector2f(316.5f, 651.0f));
    life[1].setFillColor(Color::Red);

    life[2].setSize(Vector2f(20.0f, 20.0f));
    life[2].setPosition(Vector2f(337.5f, 651.0f));
    life[2].setFillColor(Color::Red);

    life[3].setSize(Vector2f(20.0f, 20.0f));
    life[3].setPosition(Vector2f(358.5f, 651.0f));
    life[3].setFillColor(Color::Red);

    life[4].setSize(Vector2f(20.0f, 20.0f));
    life[4].setPosition(Vector2f(379.5f, 651.0f));
    life[4].setFillColor(Color::Red);

    life[5].setSize(Vector2f(20.0f, 20.0f));
    life[5].setPosition(Vector2f(400.5f, 651.0f));
    life[5].setFillColor(Color::Red);

    life[6].setSize(Vector2f(20.0f, 20.0f));
    life[6].setPosition(Vector2f(421.5f, 651.0f));
    life[6].setFillColor(Color::Red);

    life[7].setSize(Vector2f(20.0f, 20.0f));
    life[7].setPosition(Vector2f(442.5f, 651.0f));
    life[7].setFillColor(Color::Red);

    life[8].setSize(Vector2f(20.0f, 20.0f));
    life[8].setPosition(Vector2f(463.5f, 651.0f));
    life[8].setFillColor(Color::Red);

    life[9].setSize(Vector2f(20.0f, 20.0f));
    life[9].setPosition(Vector2f(484.5f, 651.0f));
    life[9].setFillColor(Color::Red);



    if(health > 0 && health <= 10) for(int i = 0; i < 1; i++) window.draw(life[i]);

    else if(health > 10 && health <= 20) for(int i = 0; i < 2; i++) window.draw(life[i]);

    else if(health > 20 && health <= 30) for(int i = 0; i < 3; i++) window.draw(life[i]);

    else if(health > 30 && health <= 40) for(int i = 0; i < 4; i++) window.draw(life[i]);

    else if(health > 40 && health <= 50) for(int i = 0; i < 5; i++) window.draw(life[i]);

    else if(health > 50 && health <= 60) for(int i = 0; i < 6; i++) window.draw(life[i]);

    else if(health > 60 && health <= 70) for(int i = 0; i < 7; i++) window.draw(life[i]);

    else if(health > 70 && health <= 80) for(int i = 0; i < 8; i++) window.draw(life[i]);

    else if(health > 80 && health <= 90) for(int i = 0; i < 9; i++) window.draw(life[i]);

    else if(health > 90) for(int i = 0; i < 10; i++) window.draw(life[i]);


}

void drawAbilities(RenderWindow& window, Texture* tab1, Texture* tab2){

    RectangleShape abilities[2];

    abilities[0].setSize(Vector2f(40.0f, 40.0f));
    abilities[0].setPosition(Vector2f(127.25f, 631.0f));
    abilities[0].setFillColor(Color::White);
    abilities[0].setTexture(tab1);

    abilities[1].setSize(Vector2f(40.0f, 40.0f));
    abilities[1].setPosition(Vector2f(632.75f, 631.0f));
    abilities[1].setFillColor(Color::White);
    abilities[1].setTexture(tab2);

    window.draw(abilities[0]);
    window.draw(abilities[1]);


}





#endif // HUD_H_INCLUDED
