#ifndef SCENEMENU_H_INCLUDED
#define SCENEMENU_H_INCLUDED
#include <SFML/Graphics.hpp>
#include <SFML/Audio.hpp>
#include <iostream>
#include <math.h>
#include <cstdlib>
#include <vector>
#include "menu.h"
using namespace sf;


int menu(RenderWindow &window){

    bool closed = false;
    Menu menu(window);
    Event menuE;
    int option;

    while(window.isOpen() && !closed){

        if(menu.GetMenuB()){
            option = menu.update(menuE, window);
            menu.draw(window);
            closed = menu.isClosed();
        }

        window.display();
    }



    return option;
}



#endif // SCENEMENU_H_INCLUDED
