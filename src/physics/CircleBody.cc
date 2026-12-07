#include "CircleBody.h"
#include <iostream>

using namespace std;

CircleBody::CircleBody(
    const Vector2f &position, const Vector2f &velocity, const float radius, const float mass)
    : m_velocity(velocity)
    , m_acceleration({0.f, 0.f})
    , m_mass(mass)
    , m_invM(mass > 0 ? 1 / mass : 0)
{
    setPosition(position);
    setRadius(radius);
    setOrigin({radius, radius});
    setFillColor(Color::Red);
}

CircleBody::CircleBody(const CircleBody &other)
    : m_shape(other.getShape())
    , m_velocity(other.getVelocity())
    , m_acceleration({0.f, 0.f})
    , m_mass(other.getMass())
    , m_invM(other.getMass() > 0 ? 1 / other.getMass() : 0)
{
    setPosition(other.getPosition());
    setRadius(other.getRadius());
    setOrigin({other.getRadius(), other.getRadius()});
    setFillColor(Color::Yellow);
}

CircleBody &CircleBody::operator=(const CircleBody &other)
{
    if (this == &other) {
        return *this;
    }
    m_shape        = other.getShape();
    m_velocity     = other.getVelocity();
    m_acceleration = {};
    m_mass         = other.getMass();
    m_invM         = other.getMass() > 0 ? 1 / other.getMass() : 0;
    return *this;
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

void CircleBody::draw(const RenderWindow &window) const
{
    draw(window);
}

CircleShape CircleBody::getShape() const
{
    return m_shape;
}

void CircleBody::setShape(const CircleShape &value)
{
    this->m_shape = value;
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
