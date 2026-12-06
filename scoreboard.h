#ifndef SCOREBOARD_H_INCLUDED
#define SCOREBOARD_H_INCLUDED
#include <cstring>
#include "data.h"
using namespace sf;

class Scoreboard{

    private:
        int Points;
        float Time;
        char Name[21];

    public:
        Scoreboard();
        ~Scoreboard();
        void setPoints(int x){Points = x;}
        void setTime(float x){Time = x;}
        void setName(char NewName[21]){strcpy(Name, NewName);}
        int getPoints(){return Points;}
        float getTime(){return Time;}
        char *getName(){return Name;}
        bool leerEnDisco(int pos);
        void grabarEnDisco();
        void Save(Data data, char Name[21]);

};

#endif // SCOREBOARD_H_INCLUDED
