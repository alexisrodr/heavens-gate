#ifndef SELECTION_H_INCLUDED
#define SELECTION_H_INCLUDED
#include "SFML/Graphics.hpp"
#include <cstring>
using namespace sf;

#define MAX_NUMBER_OF_ABILITIES 6


class Selection{

    public:
        Selection(RenderWindow& window, Texture textures[], String text);
        ~Selection();

        bool GetSelectionB(){return selectionB;}

        void draw(RenderWindow& window);
        void SetTitle(Vector2f vector2f);
        void MoveUp(int picked, int blocked);
        void MoveDown(int picked, int blocked);
        void MoveLeft(int picked, int blocked);
        void MoveRight(int picked, int blocked);
        int update(Event selectE, RenderWindow& window, int picked, int blocked);
        void SetBool(bool x){selectionB = x;}
        bool isClosed();

    private:
        RectangleShape backg, selectionBody[MAX_NUMBER_OF_ABILITIES];
        Texture stexture;
        int SelectedItemIndex;
        Font font;
        Text title, brand;
        RectangleShape rectSelect[MAX_NUMBER_OF_ABILITIES];
        bool selectionB = true;

} ;

/*void loadingScreen4(RenderWindow& window){

    Font font;
    font.loadFromFile("images/JustMyType.otf");
    Text loading;

    loading.setFont(font);
    loading.setFillColor(Color::White);
    loading.setString("Loading game...");
    loading.setPosition(Vector2f(250.0f, 300.0f));
    loading.setCharacterSize(70);


    window.clear(Color::Black);
    window.draw(loading);

}*/


#endif // SELECTION_H_INCLUDED
