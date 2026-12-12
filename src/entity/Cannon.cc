#include "Cannon.h"

#include <SFML/Graphics/RenderWindow.hpp>
#include <SFML/Window/Mouse.hpp>
#include <cmath>

Cannon::Cannon(const RenderWindow &window)
{
    m_mousePos        = window.mapPixelToCoords(Mouse::getPosition(window));
    const float angle = atan2(-m_mousePos.y, m_mousePos.x) * 180 / 3.1415;

    setPosition({1000, 900});
    setFillColor(Color::Yellow);
    setOrigin({getSize().x / 2, getSize().y / 2});

    setRotation(radians(angle));
}
void Cannon::update(const RenderWindow &window, float dt)
{
    m_mousePos        = window.mapPixelToCoords(Mouse::getPosition(window));
    const float angle = atan2(-m_mousePos.y, m_mousePos.x) * 180 / 3.1415;

    setPosition({1000, 900});
    setRotation(radians(angle));
}

void Cannon::handleEvent(const std::optional<Event> &event) const
{
    // cannon shot.
}

void Cannon::draw(const RenderWindow &window)
{
    draw(window);
}
