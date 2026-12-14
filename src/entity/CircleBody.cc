#include "CircleBody.h"

#include "LineBody.h"
#include <iostream>

using namespace std;

CircleBody::CircleBody(
    const Vector2f &position, const Vector2f &velocity, const float radius, const float mass)
    : m_line(LineBody(position, {position.x + radius, position.y}, 4))
    , m_velocity(velocity)
    , m_acceleration({0.f, 0.f})
    , m_mass(mass)
    , m_invM(mass > 0 ? 1 / mass : 0)
    , m_gravity({0, 9.8})
    , m_angle(0)
    , m_angularVelocity(20)
{
    setPosition(position);
    setRadius(radius);
    setOrigin({radius, radius});
    setFillColor(Color::Red);
}

bool CircleBody::contains(const Vector2f &point) const
{
    const auto  center = getPosition();
    const float dx     = point.x - center.x;
    const float dy     = point.y - center.y;
    return dx * dx + dy * dy <= getRadius() * getRadius();
}

void CircleBody::handleEvent(const RenderWindow &window, const optional<Event> &event) const {}

void CircleBody::update(const float dt)
{
    m_line.update(getPosition(), {getPosition().x + getRadius(), getPosition().y}); // in Line

    m_velocity += m_acceleration * dt;
    m_velocity += m_gravity * dt;
    m_angle    += m_angularVelocity * dt;

    setPosition(getPosition() + m_velocity * dt);
    setRotation(radians(m_angle));
    m_line.setPosition(getPosition() + m_velocity * dt);
    m_line.setRotation(radians(m_angle));

    cout << getRotation().asDegrees() << endl;
    m_acceleration = {};
}

void CircleBody::draw(RenderWindow &window) const
{
    window.draw(*this);
    m_line.draw(window);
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
