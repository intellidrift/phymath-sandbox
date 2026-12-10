#include "World.h"

#include "../physics/CircleBody.h"
#include "Engine.h"
#include <memory>

using namespace std;
using namespace sf;

World::World(const Vector2u &bounds)
    : m_bounds(bounds)
    , m_font(Font(Engine::fontPath))
    , m_textField(m_font)
    , m_cannon({30, 60})
{

    // NOTE: хранить чиселки в файле. А потом загружать.
    CircleBody ball1({100, 100}, {3.5255f, 5.5235f}, 25);
    CircleBody ball2({200, 200}, {2.532f, 5.525f}, 20);
    CircleBody ball3({300, 300}, {4.35f, 1.5235}, 30);

    m_bodies.push_back(make_unique<CircleBody>(ball1));
    m_bodies.push_back(make_unique<CircleBody>(ball2));
    m_bodies.push_back(make_unique<CircleBody>(ball3));

    Text debugInfo(m_font);
    debugInfo.setPosition({10, 10});
    debugInfo.setCharacterSize(16);

    m_texts.push_back(make_unique<Text>(debugInfo));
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

void World::resolveWindowBounds(CircleBody &body) const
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

void World::resolveCollision(CircleBody &a, CircleBody &b) const
{
    const Vector2f diff      = b.getPosition() - a.getPosition();
    const float    dist      = diff.length();
    const float    rSum      = a.getRadius() + b.getRadius();
    const float    totalMass = a.getMass() + b.getMass();

    // Вдолбление в друг друга.
    if (dist >= rSum)
        return;

    const float    penetration = rSum - dist;
    const Vector2f normal      = (dist > 0.0001f) ? (diff / dist) : Vector2f(1.f, 0.f);

    a.setPosition(a.getPosition() - normal * penetration * (b.getMass() / totalMass));
    b.setPosition(b.getPosition() + normal * penetration * (a.getMass() / totalMass));

    const Vector2f relVec         = b.getVelocity() - a.getVelocity();
    const float    velAlongNormal = relVec.dot(normal);
    if (velAlongNormal > 0)
        return;

    constexpr float restitution  = 0.5;

    // Аккумулируем с учетом упругости.
    float j                      = -(restitution + 1.0f) * velAlongNormal;
    // Аккумулируем с учетом масс.
    j                           /= (1.0 / a.getMass() + 1.0 / b.getMass());

    // Нормализуем...
    const Vector2f impulse       = j * normal;

    a.setVelocity(a.getVelocity() - impulse / a.getMass());
    b.setVelocity(b.getVelocity() + impulse / b.getMass());
}

void World::render(RenderWindow &window, const float dt)
{
    const float dtFrequency = 1.f / dt;
    const auto mousePos = static_cast<Vector2f>(Mouse::getPosition(window));

    window.clear(Color(50, 50, 50));


    for (auto &a : m_bodies) {
        a->draw(window);
        for (auto &b : m_bodies) {
            if (a == b) {
                continue;
            }
            resolveCollision(*a, *b);
        }
    }
    m_textField.draw(window);

    const float angle = -atan2(mousePos.y, mousePos.x) * 180 / 3.1415;
    m_cannon.setPosition({1000, 900});
    m_cannon.setFillColor(Color::Yellow);
    m_cannon.setOrigin({m_cannon.getSize().x / 2, m_cannon.getSize().y / 2});

    m_cannon.setRotation(radians(angle));
    window.draw(m_cannon);

    for (auto &text : m_texts) {
        window.draw(*text);
        string infoText = "FPS: " + to_string(dtFrequency) + "\n" + "MousePos: " + "x: "
                          + to_string(mousePos.x) + " y:" + to_string(mousePos.y);
        text->setString(infoText);
    }

    window.display();
}