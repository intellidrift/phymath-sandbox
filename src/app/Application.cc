#include "Application.h"

Application::Application()
    : mode(Vector2u(screenWidth, screenHeight))
    , window(mode, title)
    , font("font.ttf")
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
        if (const auto *key = event->getIf<Event::KeyReleased>()) {
            if (key->code == Keyboard::Key::Space) {
                isPaused = !isPaused;
            }

        }

        world.handleEvent(window, event);
    }
}

void Application::update()
{
    if (!isPaused) {
        world.update(dt);
    }
}

void Application::draw()
{
    window.clear(Color(50, 50, 50));
    world.render(window, dt);
    window.display();
}

void Application::tick()
{
    // if (dt > 0.1f)
    //     dt = 0.1f;
    dt = clock.restart().asSeconds();
}
