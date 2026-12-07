#include "World.h"

#include <iostream>
#include <memory>

#include "../physics/CircleBody.h"

using namespace std;
using namespace sf;

World::World(const Vector2u &bounds)
    : m_bounds(bounds)
    , m_font(Font("font.ttf"))
    , m_text(m_font)
    , m_textField(m_font)
{
    CircleBody ball1({100, 100}, {3.5255f, 5.5235f}, 15);
    CircleBody ball2({200, 200}, {2.532f, 5.525f}, 15);
    CircleBody ball3({300, 300}, {4.35f, 1.5235}, 20);

    m_bodies.push_back(make_unique<CircleBody>(ball1));
    m_bodies.push_back(make_unique<CircleBody>(ball2));
    m_bodies.push_back(make_unique<CircleBody>(ball3));
}

void World::handleEvent(const RenderWindow &window, const optional<Event> &event)
{
    m_textField.handleEvent(event);
    if (event->getIf<Event::KeyPressed>()) {
        for (const auto &body : m_bodies) {
            body->handleEvent(event);
        }
    }
}

void World::update(const float dt)
{
    m_textField.update(dt);
    for (auto &body : m_bodies) {
        body->update(dt);
        resolveWindowBounds(*body);
    }
}

void World::resolveWindowBounds(CircleBody &body)
{
    const Vector2f  pos    = body.getPosition();
    const float     r      = body.getRadius();
    constexpr float offset = 5;

    if (m_bounds.y - offset < pos.y + r) {
        body.setVelocity({body.getVelocity().x, -body.getVelocity().y});
    } else if (pos.y - r < offset) {
        body.setVelocity({body.getVelocity().x, -body.getVelocity().y});
    } else if (m_bounds.x - offset < pos.x + r) {
        body.setVelocity({-body.getVelocity().x, body.getVelocity().y});
    } else if (pos.x - r < offset) {
        body.setVelocity({-body.getVelocity().x, body.getVelocity().y});
    }
}

void World::render(RenderWindow &window, const float dt)
{
    m_textField.draw(window);
    for (auto &ball : m_bodies) {
        window.draw(*ball);
    }

    //fps counter
    const float  dtFreq = 1.f / dt;
    const String str    = to_wstring(dtFreq);
    m_text.setString(str);
    window.draw(m_text);
}