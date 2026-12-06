#include <SFML/Graphics.hpp>
#include <iostream>
#include "menu.h"
#include "data.h"
#include "scoreboard.h"
using namespace sf;

Menu::Menu(RenderWindow &window)
{

    btexture.loadFromFile("images/sky2.png");
    backg.setSize(Vector2f(window.getSize().x, window.getSize().y));
    backg.setFillColor(Color::White);
    backg.setPosition(Vector2f(0.0f, 0.0f));
    backg.setTexture(&btexture);

    font.loadFromFile("images/JustMyType.otf");

    title.setFont(font);
    title.setFillColor(Color::Black);
    title.setString("Heaven's Gate");
    title.setPosition(Vector2f(150.0f, 100.0f));
    title.setCharacterSize(120);
    title.setOutlineColor(Color::White);
    title.setOutlineThickness(1.5f);

    brand.setFont(font);
    brand.setFillColor(Color::Black);
    brand.setString("Developed by CryoXz, 2018.");
    brand.setPosition(Vector2f(20.0f, 650.0f));
    brand.setCharacterSize(25);
    brand.setOutlineColor(Color::Magenta);
    brand.setOutlineThickness(0.4f);

    menu[0].setFont(font);
    menu[0].setFillColor(Color::Red);
    menu[0].setString("Play");
    menu[0].setPosition(Vector2f(380.0f, 270.0f));
    menu[0].setCharacterSize(60);

    menu[1].setFont(font);
    menu[1].setFillColor(Color::Black);
    menu[1].setString("How To Play");
    menu[1].setPosition(Vector2f(300.0f, 350.0f));
    menu[1].setCharacterSize(60);

    menu[2].setFont(font);
    menu[2].setFillColor(Color::Black);
    menu[2].setString("Scoreboard");
    menu[2].setPosition(Vector2f(312.0f, 430.0f)); ////302.0f, 350.0f
    menu[2].setCharacterSize(60);

    menu[3].setFont(font);
    menu[3].setFillColor(Color::Black);
    menu[3].setString("Quit");
    menu[3].setPosition(Vector2f(380.0f, 510.0f));
    menu[3].setCharacterSize(60);

    SelectedItemIndex = 0;
    menuB = true;
}

Menu::~Menu()
{
}

void Menu::draw(RenderWindow &window)
{

    window.clear(Color::White);

    window.draw(backg);

    window.draw(title);

    window.draw(brand);

    for (int i = 0; i < MAX_NUMBER_OF_ITEMS; i++)
        window.draw(menu[i]);
}

void Menu::MoveUp()
{

    if (SelectedItemIndex - 1 >= 0)
    {
        menu[SelectedItemIndex].setFillColor(Color::Black);
        SelectedItemIndex--;
        menu[SelectedItemIndex].setFillColor(Color::Red);
    }
}

void Menu::MoveDown()
{

    if (SelectedItemIndex + 1 < MAX_NUMBER_OF_ITEMS)
    {
        menu[SelectedItemIndex].setFillColor(Color::Black);
        SelectedItemIndex++;
        menu[SelectedItemIndex].setFillColor(Color::Red);
    }
}

int Menu::update(Event menuE, RenderWindow &window)
{

    while (window.pollEvent(menuE))
    {

        if (menuE.type == menuE.Closed)
            window.close();

        if (menuE.type == menuE.KeyReleased)
        {
            if (menuE.key.code == Keyboard::Up || menuE.key.code == Keyboard::W)
            {
                MoveUp();
            }

            if (menuE.key.code == Keyboard::Down || menuE.key.code == Keyboard::S)
            {
                MoveDown();
            }
            if (menuE.key.code == Keyboard::Return)
            {
                if (SelectedItemIndex == 0)
                {

                    menuB = false;
                    return 1;
                }
                if (SelectedItemIndex == 1)
                {

                    menuB = false;
                    return 2;
                }

                if (SelectedItemIndex == 2)
                {
                    menuB = false;
                    return 3;
                }

                if (SelectedItemIndex == 3)
                {
                    window.close();
                }
            }

            if (menuE.key.code == Keyboard::Escape)
            {

                menuB = false;
                return 4;
            }
        }
    }

    return 0;
}

bool Menu::isClosed()
{

    if (!menuB)
    {
        return true;
    }
    else
    {
        return false;
    }
}
