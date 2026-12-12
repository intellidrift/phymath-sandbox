#include "Engine.h"

const int Engine::screenWidth  = 2000;
const int Engine::screenHeight = 1000;

const string Engine::title     = "Phymath-sandbox";
const string Engine::fontPath  = "font.ttf";

Engine::Engine()
    : mode(Vector2u(screenWidth, screenHeight))
    , window(mode, title)
    , font(fontPath)
    , world(Vector2u(screenWidth, screenHeight))
{
    window.setFramerateLimit(144);
    window.setVerticalSyncEnabled(true);
}

void Engine::run()
{
    while (window.isOpen()) {
        dt = clock.restart().asSeconds();
        processEvents();
        if (!isPaused) {
            world.update(dt);
        }
        world.render(window, dt);
    }
}

void Engine::processEvents()
{
    while (const optional<Event> event = window.pollEvent()) {
        if (event->is<Event::Closed>()) {
            window.close();
        } else if (const auto *keyPressed = event->getIf<Event::KeyPressed>()) {
            if (keyPressed->code == Keyboard::Key::Escape) {
                window.close();
            }
        } else if (const auto *keyRelease = event->getIf<Event::KeyReleased>()) {
            if (keyRelease->code == Keyboard::Key::Space) {
                isPaused = !isPaused;
            }
        }
        world.handleEvent(window, event);
    }
}

// NOTE: Utils
float Engine::randFloat(const float min, const float max)
{
    random_device             rd;
    mt19937                   gen(rd());
    uniform_real_distribution dist(min, max);

    return dist(gen);
}


