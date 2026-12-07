#include "App.h"

const int App::screenWidth  = 2000;
const int App::screenHeight = 1000;

const string App::title     = "Phymath-sandbox";
const string App::fontPath  = "font.ttf";

App::App()
    : mode(Vector2u(screenWidth, screenHeight))
    , window(mode, title)
    , font(fontPath)
    , world(Vector2u(screenWidth, screenHeight))
{
    window.setFramerateLimit(144);
    window.setVerticalSyncEnabled(true);
}

void App::run()
{
    while (window.isOpen()) {
        tick();
        processEvents();
        update();
        draw();
    }
}

void App::processEvents()
{
    while (const optional<Event> event = window.pollEvent()) {
        if (event->is<Event::Closed>()) {
            window.close();
        }
        if (const auto *key = event->getIf<Event::KeyPressed>()) {
            if (key->code == Keyboard::Key::Escape) {
                window.close();
            }
        }
        if (const auto *key = event->getIf<Event::KeyReleased>()) {
            if (key->code == Keyboard::Key::Space) {
                isPaused = !isPaused;
            }
        }

        world.handleEvent(window, event);
    }
}

void App::update()
{
    if (!isPaused) {
        world.update(dt);
    }
}

void App::draw()
{
    world.render(window, dt);
}

float App::randFloat(const float min, const float max)
{
    static std::random_device             rd;
    static std::mt19937                   gen(rd());
    static std::uniform_real_distribution dist(min, max);
    return dist(gen);
}

void App::tick()
{
    dt = clock.restart().asSeconds();
    if (dt > 0.1f)
        dt = 0.1f;
}
