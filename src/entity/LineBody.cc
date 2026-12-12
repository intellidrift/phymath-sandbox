#include "LineBody.h"

#include <cmath>

LineBody::LineBody(const Vector2f &from, const Vector2f &to, const float thickness)
    : m_thickness(thickness)
{
    const Vector2f delta  = to - from;
    const float    length = sqrt(delta.x * delta.x + delta.y * delta.y);

    setSize({length, m_thickness});
    setOrigin({0, m_thickness / 2.f});
    setPosition(from);
    setRotation(radians(atan2(delta.y, delta.x)));
    setFillColor(Color::Blue);
}

void LineBody::update(const Vector2f &from, const Vector2f &to)
{
    const Vector2f delta  = to - from;
    const float    length = sqrt(delta.x * delta.x + delta.y * delta.y);

    setSize({length, m_thickness / 2});
    setPosition(from);
    setRotation(radians(atan2(delta.y, delta.x)));
}

void LineBody::handleEvent() const {}

void LineBody::draw(RenderWindow &window) const
{
    window.draw(*this);
}