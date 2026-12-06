#ifndef DATA_H_INCLUDED
#define DATA_H_INCLUDED
#include <cstring>

class Data{

    private:
        int FirstAbility, SecondAbility, Points;
        float Time;
    public:
        Data(){
            FirstAbility = 9999;
            SecondAbility = 9999;
            Points = 0;
        };
        ~Data(){};
        void setFirstAbility(int x){FirstAbility = x;}
        void setSecondAbility(int x){SecondAbility = x;}
        void setPoints(int x){Points = x;}
        void setTime(float x){Time = x;}
        int getFirstAbility(){return FirstAbility;}
        int getSecondAbility(){return SecondAbility;}
        int getPoints(){return Points;}
        float getTime(){return Time;}
        bool leerEnDisco(){
            bool leyo;
            FILE *p;
            p=fopen("data.txt", "rb+");
            if(p==NULL) exit(1);
            leyo = fread(this, sizeof *this, 1, p);
            fclose(p);
            return leyo;
        }
        void grabarEnDisco(){
            FILE *p;
            p=fopen("data.txt", "wb");
            if(p==NULL) exit(1);
            fwrite(this, sizeof *this, 1, p);
            fclose(p);
        }



};


#endif // DATA_H_INCLUDED
