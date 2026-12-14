#ifndef PHYMATH_SANDBOX_APPLICATION_H
#define PHYMATH_SANDBOX_APPLICATION_H

#include "World.h"
#include <SFML/Graphics.hpp>
#include <SFML/System.hpp>
#include <SFML/Window.hpp>
#include <random>

using namespace std;
using namespace sf;

class Engine final
{
    VideoMode    mode;
    RenderWindow window;
    Clock        clock;
    Font         font;

    float dt       = 0.f;
    bool  isPaused = false;

    World world;

    void processEvents();

public:
    Engine();
    ~Engine() = default;
    void               run();
    static float       randFloat(float min, float max);
    static VertexArray setLine(Vector2f from, Vector2f to);

    static const string title;
    static const string fontPath;
    static const int    screenWidth;
    static const int    screenHeight;
};

#endif //PHYMATH_SANDBOX_APPLICATION_H
