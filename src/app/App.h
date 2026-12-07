#ifndef PHYMATH_SANDBOX_APPLICATION_H
#define PHYMATH_SANDBOX_APPLICATION_H

#include "../world/World.h"
#include <SFML/Graphics.hpp>
#include <SFML/System.hpp>
#include <SFML/Window.hpp>
#include <random>

using namespace std;
using namespace sf;

class App final
{
    VideoMode    mode;
    RenderWindow window;
    Clock        clock;
    Font         font;

    float dt       = 0.f;
    bool  isPaused = false;

    World world;

    void processEvents();
    void update();
    void draw();

public:
    App();
    ~App() = default;
    void         run();
    void         tick();

    static float randFloat(float min, float max);

    static const string title;
    static const string fontPath;
    static const int    screenWidth;
    static const int    screenHeight;
};

#endif //PHYMATH_SANDBOX_APPLICATION_H
