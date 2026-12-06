#include <SFML/Graphics.hpp>
#include <iostream>
#include "scoreboard.h"
#include "data.h"

using namespace sf;

Scoreboard::Scoreboard(){



}

Scoreboard::~Scoreboard(){



}

bool Scoreboard::leerEnDisco(int pos){

        bool leyo;
        FILE *p;
        p=fopen("scoreboard.txt", "rb+");
        if(p==NULL) exit(1);
        fseek(p, sizeof *this * pos, 0);
        leyo = fread(this, sizeof *this, 1, p);
        fclose(p);
        return leyo;

}

void Scoreboard::grabarEnDisco(){

        FILE *p;
        p=fopen("scoreboard.txt", "ab");
        if(p==NULL) exit(1);
        fwrite(this, sizeof *this, 1, p);
        fclose(p);

}

void Scoreboard::Save(Data data, char savedname[21]){

    setPoints(data.getPoints());
    setTime(data.getTime());
    setName(savedname);

}

