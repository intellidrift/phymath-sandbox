#include "Application.h"

Application::Application()
    : mode(Vector2u(screenWidth, screenHeight))
    , window(mode, title)
    , world(Vector2u(screenWidth, screenHeight))
{
    window.setFramerateLimit(144);
    window.setVerticalSyncEnabled(true);
}

void Application::run()
{
    while (window.isOpen()) {
        tick();
        processEvents();
        update();
        draw();
    }
}

void Application::processEvents()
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
        world.handleEvent(event);
    }
}

void Application::update()
{
    world.nextState(dt);
}

void Application::draw()
{
    window.clear(Color::Cyan);
    world.render(window);
    window.display();
}

void Application::tick()
{
    if (dt > 0.1f)
        dt = 0.1f;
    dt = clock.restart().asSeconds();
}
