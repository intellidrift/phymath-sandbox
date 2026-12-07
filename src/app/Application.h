#ifndef PHYMATH_SANDBOX_APPLICATION_H
#define PHYMATH_SANDBOX_APPLICATION_H

#include "../world/World.h"
#include <SFML/Graphics.hpp>
#include <SFML/System.hpp>
#include <SFML/Window.hpp>

using namespace std;
using namespace sf;

class Application final
{
private:
    const String title        = "Phymath-sandbox";
    const int    screenWidth  = 2000;
    const int    screenHeight = 1000;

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
    Application();
    ~Application() = default;
    void run();
    void tick();
};

#endif //PHYMATH_SANDBOX_APPLICATION_H
