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
{
    CircleBody ball1({200, 200}, {3, 5});
    CircleBody ball2({500, 200}, {2, 5});
    CircleBody ball3({1000, 1000}, {0, 0});

    m_bodies.push_back(make_unique<CircleBody>(ball1));
    m_bodies.push_back(make_unique<CircleBody>(ball2));
    m_bodies.push_back(make_unique<CircleBody>(ball3));

    m_text.setCharacterSize(48);
    m_text.setFillColor(Color::White);
    m_text.setString("hello world");
    m_text.setPosition({20, 20});
}

void World::handleEvent(const RenderWindow &window, const optional<Event> &event)
{
    if (event->getIf<Event::KeyPressed>()) {
        for (const auto &body : m_bodies) {
            body->handleEvent(event);
        }
    }
}

void World::update(const float dt)
{
    for (auto &body : m_bodies) {
        body->update(dt);
        resolveWindowBounds(*body);
    }
}

void World::resolveWindowBounds(CircleBody &body)
{
    const Vector2f pos = body.getPosition();
    const float    r   = body.getRadius();

    if (constexpr float offset = 5; m_bounds.y - offset < pos.y + r || pos.y - r < offset) {
        body.setVelocity({body.getVelocity().x, -body.getVelocity().y});
        body.setPosition({body.getPosition().x, body.getPosition().y});

    } else if (m_bounds.x - offset < pos.x + r || pos.x < offset) {
        body.setVelocity({-body.getVelocity().x, body.getVelocity().y});
        body.setPosition({body.getPosition().x - offset, body.getPosition().y});
    }
}

void World::render(RenderWindow &window, float dt)
{
    const float dtFreq = 1.f / dt;
    const String str = to_wstring(dtFreq);
    m_text.setString(str);

    for (auto &ball : m_bodies) {
        window.draw(*ball);
    }

    window.draw(m_text);
}