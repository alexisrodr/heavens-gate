#ifndef MENU_H_INCLUDED
#define MENU_H_INCLUDED
#include "SFML/Graphics.hpp"
using namespace sf;

#define MAX_NUMBER_OF_ITEMS 4


class Menu{

    public:
        Menu(RenderWindow& window);
        ~Menu();

        bool GetMenuB(){return menuB;}

        void draw(RenderWindow& window);
        void MoveUp();
        void MoveDown();
        int update(Event menuE, RenderWindow& window);
        void SetBool(bool x){menuB = x;}
        bool isClosed();

    private:
        RectangleShape backg, menuBody[MAX_NUMBER_OF_ITEMS];
        Texture btexture;
        int SelectedItemIndex;
        Font font;
        Text menu[MAX_NUMBER_OF_ITEMS], title, brand;
        bool menuB = true;

} ;

#endif // MENU_H_INCLUDED
