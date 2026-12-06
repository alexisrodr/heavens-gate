#include <SFML/Graphics.hpp>
#include "platform.h"
#include "collider.h"
using namespace sf;

Platform::Platform(Texture* texture, Vector2f size, Vector2f position){

    body.setSize(size);
    body.setOrigin(size / 2.0f);
    body.setTexture(texture);
    body.setPosition(position);
    body.setFillColor(Color::White);
    body.setTexture(texture);

}

Platform::~Platform(){


}

void Platform::draw(RenderWindow& window){

    window.draw(body);

}
