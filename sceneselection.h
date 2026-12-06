#ifndef SCENESELECTION_H_INCLUDED
#define SCENESELECTION_H_INCLUDED
#include <SFML/Graphics.hpp>
#include <SFML/Audio.hpp>
#include <iostream>
#include <math.h>
#include <cstdlib>
#include <vector>
#include "selection.h"
#include "textures.h"
#include "data.h"
using namespace sf;


int selection(RenderWindow &window){

    Texture textures[23];
    loadTextures(textures);

    bool closed = false, closed2 = false;
    Selection select1(window, textures, "Choose your first ability");
    Selection select2(window, textures, "Choose your second ability");
    select2.SetTitle(Vector2f(20.0f, 100.0f));
    Event selectE;
    Data data;
    data.leerEnDisco();
    int newPoints = data.getPoints();
    float newTime = data.getTime();
    int firstSelection = 100000000, secondSelection = 100000001, blocked = 10000000;

    while(window.isOpen() && !closed2){

        if(select1.GetSelectionB() && !closed){
            firstSelection = select1.update(selectE, window, 99, 99);
            if(firstSelection == 4){
            blocked = 5;
            }
            else if(firstSelection == 5){
                blocked = 4;
            }
            select1.draw(window);
            closed = select1.isClosed();
        }
        else if(select2.GetSelectionB() && !closed2){
            secondSelection = select2.update(selectE, window, firstSelection, blocked);
            select2.draw(window);
            closed2 = select2.isClosed();
        }

        window.display();

    }

    data.setFirstAbility(firstSelection);
    data.setSecondAbility(secondSelection);
    data.setPoints(newPoints);
    data.setTime(newTime);
    data.grabarEnDisco();


    return 1;
}



#endif // SCENESELECTION_H_INCLUDED
