#ifndef CONSOLE_H_INCLUDED
#define CONSOLE_H_INCLUDED
#include "SFML/Graphics.hpp"
using namespace sf;

#define MAX_NUMBER_OF_ITEMSS 6


class Console{

    public:
        Console(RenderWindow& window);
        ~Console();

        bool GetConsoleB(){return ConsoleB;}

        void draw(RenderWindow& window);
        void MoveUp();
        void MoveDown();
        void MoveLeft();
        void MoveRight();
        int update(Event event, RenderWindow& window);
        void SetBool(bool x){ConsoleB = x;}
        bool isClosed();

    private:
        RectangleShape backg;
        int SelectedItemIndex;
        Font font;
        Text stage[MAX_NUMBER_OF_ITEMSS], title, quit;
        bool ConsoleB = true;

} ;


#endif // CONSOLE_H_INCLUDED
