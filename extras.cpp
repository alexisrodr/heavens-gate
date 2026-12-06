#include <iostream>
#include <SFML/Graphics.hpp>
using namespace sf;

void restartClocks(Clock c[], int maxNumber){

    for(int i = 0; i < maxNumber; i++){

        c[i].restart();

    }

}
