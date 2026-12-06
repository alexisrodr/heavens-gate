#include <SFML/Graphics.hpp>
#include <iostream>
#include "selection.h"
#include <cstring>
using namespace sf;

Selection::Selection(RenderWindow &window, Texture textures[], String text)
{

    backg.setSize(Vector2f(window.getSize().x, window.getSize().y));
    backg.setFillColor(Color::Black);
    backg.setPosition(Vector2f(0.0f, 0.0f));

    font.loadFromFile("images/JustMyType.otf");

    title.setFont(font);
    title.setFillColor(Color::White);
    title.setString(text);
    title.setPosition(Vector2f(50.0f, 100.0f));
    title.setCharacterSize(100);

    selectionBody[0].setFillColor(Color::White);
    selectionBody[0].setPosition(Vector2f(230.0f, 300.0f));
    selectionBody[0].setSize(Vector2f(80.0f, 80.0f));
    selectionBody[0].setTexture(&textures[12]);

    rectSelect[0].setFillColor(Color::Green);
    rectSelect[0].setPosition(Vector2f(226.0f, 296.0f));
    rectSelect[0].setSize(Vector2f(88.0f, 88.0f));

    selectionBody[1].setFillColor(Color::White);
    selectionBody[1].setPosition(Vector2f(350.0f, 300.0f));
    selectionBody[1].setSize(Vector2f(80.0f, 80.0f));
    selectionBody[1].setTexture(&textures[13]);

    rectSelect[1].setFillColor(Color::White);
    rectSelect[1].setPosition(Vector2f(346.0f, 296.0f));
    rectSelect[1].setSize(Vector2f(88.0f, 88.0f));

    selectionBody[2].setFillColor(Color::White);
    selectionBody[2].setPosition(Vector2f(470.0f, 300.0f));
    selectionBody[2].setSize(Vector2f(80.0f, 80.0f));
    selectionBody[2].setTexture(&textures[14]);

    rectSelect[2].setFillColor(Color::White);
    rectSelect[2].setPosition(Vector2f(466.0f, 296.0f));
    rectSelect[2].setSize(Vector2f(88.0f, 88.0f));

    selectionBody[3].setFillColor(Color::White);
    selectionBody[3].setPosition(Vector2f(230.0f, 400.0f));
    selectionBody[3].setSize(Vector2f(80.0f, 80.0f));
    selectionBody[3].setTexture(&textures[15]);

    rectSelect[3].setFillColor(Color::White);
    rectSelect[3].setPosition(Vector2f(226.0f, 396.0f));
    rectSelect[3].setSize(Vector2f(88.0f, 88.0f));

    selectionBody[4].setFillColor(Color::White);
    selectionBody[4].setPosition(Vector2f(350.0f, 400.0f));
    selectionBody[4].setSize(Vector2f(80.0f, 80.0f));
    selectionBody[4].setTexture(&textures[16]);

    rectSelect[4].setFillColor(Color::White);
    rectSelect[4].setPosition(Vector2f(346.0f, 396.0f));
    rectSelect[4].setSize(Vector2f(88.0f, 88.0f));

    selectionBody[5].setFillColor(Color::White);
    selectionBody[5].setPosition(Vector2f(470.0f, 400.0f));
    selectionBody[5].setSize(Vector2f(80.0f, 80.0f));
    selectionBody[5].setTexture(&textures[17]);

    rectSelect[5].setFillColor(Color::White);
    rectSelect[5].setPosition(Vector2f(466.0f, 396.0f));
    rectSelect[5].setSize(Vector2f(88.0f, 88.0f));

    SelectedItemIndex = 0;
    selectionB = true;
}

void Selection::SetTitle(Vector2f vector2f)
{

    title.setPosition(vector2f);
}

Selection::~Selection()
{
}

void Selection::draw(RenderWindow &window)
{

    window.clear(Color::White);

    window.draw(backg);

    window.draw(title);

    window.draw(brand);

    for (int i = 0; i < MAX_NUMBER_OF_ABILITIES; i++)
        window.draw(rectSelect[i]);

    for (int i = 0; i < MAX_NUMBER_OF_ABILITIES; i++)
        window.draw(selectionBody[i]);
}

void Selection::MoveUp(int picked, int blocked)
{

    if (SelectedItemIndex - 3 >= 0 && SelectedItemIndex - 3 != picked && SelectedItemIndex - 3 != blocked)
    {
        rectSelect[SelectedItemIndex].setFillColor(Color::White);
        SelectedItemIndex -= 3;
        rectSelect[SelectedItemIndex].setFillColor(Color::Green);
    }
}

void Selection::MoveDown(int picked, int blocked)
{

    if (SelectedItemIndex + 3 < MAX_NUMBER_OF_ABILITIES && SelectedItemIndex + 3 != picked && SelectedItemIndex + 3 != blocked)
    {
        rectSelect[SelectedItemIndex].setFillColor(Color::White);
        SelectedItemIndex += 3;
        rectSelect[SelectedItemIndex].setFillColor(Color::Green);
    }
}

void Selection::MoveRight(int picked, int blocked)
{

    if (SelectedItemIndex + 1 < MAX_NUMBER_OF_ABILITIES && SelectedItemIndex + 1 != picked && SelectedItemIndex + 1 != blocked)
    {
        rectSelect[SelectedItemIndex].setFillColor(Color::White);
        SelectedItemIndex++;
        rectSelect[SelectedItemIndex].setFillColor(Color::Green);
    }
}

void Selection::MoveLeft(int picked, int blocked)
{

    if (SelectedItemIndex - 1 >= 0 && SelectedItemIndex - 1 != picked && SelectedItemIndex - 1 != blocked)
    {
        rectSelect[SelectedItemIndex].setFillColor(Color::White);
        SelectedItemIndex--;
        rectSelect[SelectedItemIndex].setFillColor(Color::Green);
    }
}

int Selection::update(Event selectE, RenderWindow &window, int picked, int blocked)
{

    while (window.pollEvent(selectE))
    {

        if (selectE.type == selectE.Closed)
            window.close();

        if (selectE.type == selectE.KeyReleased)
        {
            if (selectE.key.code == Keyboard::Up || selectE.key.code == Keyboard::W)
            {
                MoveUp(picked, blocked);
            }

            if (selectE.key.code == Keyboard::Down || selectE.key.code == Keyboard::S)
            {
                MoveDown(picked, blocked);
            }

            if (selectE.key.code == Keyboard::Right || selectE.key.code == Keyboard::D)
            {
                MoveRight(picked, blocked);
            }

            if (selectE.key.code == Keyboard::Left || selectE.key.code == Keyboard::A)
            {
                MoveLeft(picked, blocked);
            }
            if (selectE.key.code == Keyboard::Return)
            {

                if (SelectedItemIndex != picked && SelectedItemIndex != blocked)
                {

                    selectionB = false;
                    return SelectedItemIndex;
                }
            }
        }
    }

    return 0;
}

bool Selection::isClosed()
{

    if (!selectionB)
    {

        return true;
    }
    else
    {
        return false;
    }
}
