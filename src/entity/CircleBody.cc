#include "CircleBody.h"

#include <complex>
#include <iostream>

using namespace std;

CircleBody::CircleBody(
    const Vector2f &position, const Vector2f &velocity, const float radius, const float mass)
    : m_line(RectangleShape({20, 20}))
    , m_velocity(velocity)
    , m_acceleration({0.f, 0.f})
    , m_mass(mass)
    , m_invM(mass > 0 ? 1 / mass : 0)
{
    setPosition(position);
    setRadius(radius);
    setOrigin({radius, radius});
    setFillColor(Color::Red);
}

void CircleBody::handleEvent(const optional<Event> &event) const
{
    // cout << "handling event circle body" << endl;
}

void CircleBody::update(const float dt)
{
    m_velocity += m_acceleration * dt;
    setPosition(getPosition() + getVelocity());
    m_acceleration = {};
}

RectangleShape CircleBody::createLine(
    const Vector2f from, const Vector2f to, const float thickness)
{
    const Vector2f delta  = to - from;
    const float    length = sqrt(delta.x * delta.x + delta.y * delta.y);

    m_line.setSize({length, thickness});
    m_line.setOrigin({0, thickness / 2.f});
    m_line.setPosition(from);
    m_line.setRotation(radians(atan2(delta.y, delta.x)));
    m_line.setFillColor(Color::Blue);
    return m_line;
}
void CircleBody::draw(RenderWindow &window)
{
    createLine(getPosition(), {getPosition().x + getRadius(), getPosition().y});
    window.draw(*this);
    m_line.setPosition(getPosition());
    window.draw(m_line);
}

Vector2f CircleBody::getVelocity() const
{
    return m_velocity;
}

void CircleBody::setVelocity(const Vector2f &value)
{
    this->m_velocity = value;
}

Vector2f CircleBody::getAcceleration() const
{
    return m_acceleration;
}

void CircleBody::setAcceleration(const Vector2f &value)
{
    this->m_acceleration = value;
}

float CircleBody::getMass() const
{
    return m_mass;
}

void CircleBody::setMass(const float value)
{
    this->m_mass = value;
}

float CircleBody::getInvM() const
{
    return m_invM;
}
void CircleBody::setInvM(const float value)
{
    m_invM = value;
}
