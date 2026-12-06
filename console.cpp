#include <SFML/Graphics.hpp>
#include <iostream>

#include "console.h"
#include "data.h"
#include "scoreboard.h"
using namespace sf;

Console::Console(RenderWindow& window){

    backg.setSize(Vector2f(window.getSize().x, window.getSize().y));
    backg.setFillColor(Color::Black);
    backg.setPosition(Vector2f(0.0f, 0.0f));

    font.loadFromFile("images/JustMyType.otf");

    title.setFont(font);
    title.setFillColor(Color::White);
    title.setString("Console");
    title.setPosition(Vector2f(300.0f, 20.0f));
    title.setCharacterSize(80);

    stage[0].setFont(font);
    stage[0].setFillColor(Color::Magenta);
    stage[0].setString("Stage 1");
    stage[0].setPosition(Vector2f(120.0f, 200.0f));
    stage[0].setCharacterSize(60);

    stage[1].setFont(font);
    stage[1].setFillColor(Color::White);
    stage[1].setString("Stage 2");
    stage[1].setPosition(Vector2f(320.0f, 200.0f)); ////302.0f, 350.0f
    stage[1].setCharacterSize(60);

    stage[2].setFont(font);
    stage[2].setFillColor(Color::White);
    stage[2].setString("Stage 3");
    stage[2].setPosition(Vector2f(520.0f, 200.0f));
    stage[2].setCharacterSize(60);

    stage[3].setFont(font);
    stage[3].setFillColor(Color::White);
    stage[3].setString("Stage 4");
    stage[3].setPosition(Vector2f(120.0f, 350.0f));
    stage[3].setCharacterSize(60);

    stage[4].setFont(font);
    stage[4].setFillColor(Color::White);
    stage[4].setString("Stage 5");
    stage[4].setPosition(Vector2f(320.0f, 350.0f));
    stage[4].setCharacterSize(60);

    stage[5].setFont(font);
    stage[5].setFillColor(Color::White);
    stage[5].setString("Quit");
    stage[5].setPosition(Vector2f(520.0f, 350.0f));
    stage[5].setCharacterSize(60);


    SelectedItemIndex = 0;
    ConsoleB = true;

}

Console::~Console(){



}

void Console::draw(RenderWindow& window){

    window.clear(Color::White);

    window.draw(backg);

    window.draw(title);

    window.draw(quit);

    for(int i = 0; i < MAX_NUMBER_OF_ITEMSS; i++)
    window.draw(stage[i]);


}

void Console::MoveUp(){

    if(SelectedItemIndex - 3 >= 0){
        stage[SelectedItemIndex].setFillColor(Color::White);
        SelectedItemIndex -= 3;
        stage[SelectedItemIndex].setFillColor(Color::Magenta);

    }
}

void Console::MoveDown(){

    if(SelectedItemIndex + 3 < MAX_NUMBER_OF_ITEMSS){
        stage[SelectedItemIndex].setFillColor(Color::White);
        SelectedItemIndex += 3;
        stage[SelectedItemIndex].setFillColor(Color::Magenta);

    }

}

void Console::MoveRight(){

    if(SelectedItemIndex + 1 < MAX_NUMBER_OF_ITEMSS){
        stage[SelectedItemIndex].setFillColor(Color::White);
        SelectedItemIndex++;
        stage[SelectedItemIndex].setFillColor(Color::Magenta);

    }

}

void Console::MoveLeft(){

    if(SelectedItemIndex - 1 >= 0){
        stage[SelectedItemIndex].setFillColor(Color::White);
        SelectedItemIndex--;
        stage[SelectedItemIndex].setFillColor(Color::Magenta);

    }
}

int Console::update(Event event, RenderWindow& window){

        while(window.pollEvent(event)){

            if(event.type == event.Closed) window.close();

            if(event.type == event.KeyReleased){
                if(event.key.code == Keyboard::Up || event.key.code == Keyboard::W){
                    MoveUp();
                }

                if(event.key.code == Keyboard::Down || event.key.code == Keyboard::S){
                    MoveDown();
                }
                if(event.key.code == Keyboard::Right || event.key.code == Keyboard::D){
                    MoveRight();
                }

                if(event.key.code == Keyboard::Left || event.key.code == Keyboard::A){
                    MoveLeft();
                }
                if(event.key.code == Keyboard::Return){
                    if(SelectedItemIndex == 0){

                        ConsoleB = false;
                        return 1;

                    }
                    if(SelectedItemIndex == 1){

                        ConsoleB = false;
                        return 2;

                    }
                    if(SelectedItemIndex == 2){

                        ConsoleB = false;
                        return 3;

                    }
                    if(SelectedItemIndex == 3){

                        ConsoleB = false;
                        return 4;

                    }
                    if(SelectedItemIndex == 4){

                        ConsoleB = false;
                        return 5;

                    }
                    if(SelectedItemIndex == 5){

                        ConsoleB = false;
                        return 6;

                    }


                }

            }

        }

    return 0;

}

bool Console::isClosed(){

    if(!ConsoleB){
        return true;
    }
    else{
        return false;
    }

}
