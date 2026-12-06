#ifndef SCENECONSOLE_H_INCLUDED
#define SCENECONSOLE_H_INCLUDED
#include <SFML/Graphics.hpp>
#include <SFML/Audio.hpp>
#include <iostream>
#include <math.h>
#include <cstdlib>
#include <vector>
#include "console.h"
using namespace sf;


int console(RenderWindow &window){

    bool closed = false;
    Console cons(window);
    Event event;
    int option;

    while(window.isOpen() && !closed){

        if(cons.GetConsoleB()){
            option = cons.update(event, window);
            cons.draw(window);
            closed = cons.isClosed();

        }

        window.display();
    }

    return option;

}



#endif // SCENECONSOLE_H_INCLUDED
