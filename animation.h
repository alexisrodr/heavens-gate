#ifndef ANIMATION_H_INCLUDED
#define ANIMATION_H_INCLUDED
#include <SFML/Graphics.hpp>
using namespace sf;

class Animation{
    public:

        Animation(Texture* texture, Vector2u imageCount, float switchTime);
        ~Animation();

        void setSwitchTime(float x){switchTime = x;}

        void update(int row, float deltaTime, bool faceRight);

        IntRect uvRect;
    private:
        Vector2u imageCount;
        Vector2u currentImage;
        float totalTime;
        float switchTime;


};

#endif // ANIMATION_H_INCLUDED
