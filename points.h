#ifndef POINTS_H_INCLUDED
#define POINTS_H_INCLUDED
#include <SFML/Graphics.hpp>
#include <SFML/Audio.hpp>
#include <iostream>
#include <math.h>
#include <cstdlib>
#include <vector>

int calculateTimePointsWinning(float elapsedTime, int stage, bool dead[]){

    int points = 0;

    if(stage == 1){

        if(elapsedTime < 45.0f) points = (45.0f - elapsedTime) * 1000;
        else points = 1000;

        if(dead[0]) points += 150;
        if(dead[1]) points += 150;
        if(dead[2]) points += 150;
        if(dead[3]) points += 150;
        if(dead[4]) points += 150;

    }

    if(stage == 2){

        if(elapsedTime < 50.0f) points = (50.0f - elapsedTime) * 2000;
        else points = 2000;

        if(dead[0]) points += 250;
        if(dead[1]) points += 250;
        if(dead[2]) points += 250;

    }

    if(stage == 3){

        if(elapsedTime < 60.0f) points = (60.0f - elapsedTime) * 3000;
        else points = 3000;

        if(dead[0]) points += 150;
        if(dead[1]) points += 150;
        if(dead[2]) points += 250;
        if(dead[3]) points += 250;
        if(dead[4]) points += 250;

    }

    if(stage == 4){

        if(elapsedTime < 80.0f) points = (80.0f - elapsedTime) * 4000;
        else points = 4000;

        if(dead[0]) points += 450;
        if(dead[1]) points += 450;
        if(dead[2]) points += 450;

    }

    if(stage == 5){

        if(elapsedTime < 65.0f) points = (65.0f - elapsedTime) * 5000;
        else points = 5000;

        if(dead[0]) points += 150;
        if(dead[1]) points += 150;
        if(dead[2]) points += 350;
        if(dead[3]) points += 350;
        if(dead[4]) points += 450;

    }

    if(stage == 6){

        points = (90.0f - elapsedTime) * 6000;

    }

    return points;

}

int calculateTimePointsDying(float elapsedTime, int stage, bool dead[]){

    int points = 0;

    if(stage == 1){

        points = 1000;

        if(dead[0]) points += 150;
        if(dead[1]) points += 150;
        if(dead[2]) points += 150;
        if(dead[3]) points += 150;
        if(dead[4]) points += 150;

    }

    if(stage == 2){

        points = 2000;
        if(dead[0]) points += 250;
        if(dead[1]) points += 250;
        if(dead[2]) points += 250;

    }

    if(stage == 3){


        points = 3000;
        if(dead[0]) points += 150;
        if(dead[1]) points += 150;
        if(dead[2]) points += 250;
        if(dead[3]) points += 250;
        if(dead[4]) points += 250;

    }

    if(stage == 4){

        points = 4000;
        if(dead[0]) points += 450;
        if(dead[1]) points += 450;
        if(dead[2]) points += 450;

    }

    if(stage == 5){

        points = 5000;
        if(dead[0]) points += 150;
        if(dead[1]) points += 150;
        if(dead[2]) points += 350;
        if(dead[3]) points += 350;
        if(dead[4]) points += 450;

    }

    if(stage == 6){

       points = 6000;

    }

    return points;

}


#endif // POINTS_H_INCLUDED
