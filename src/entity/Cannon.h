#ifndef PHYMATH_SANDBOX_CANNON_H
#define PHYMATH_SANDBOX_CANNON_H
#include <SFML/Graphics/RectangleShape.hpp>
#include <SFML/Graphics/RenderWindow.hpp>

using namespace sf;

class Cannon : public RectangleShape
{
    Vector2f m_mousePos;

public:
    explicit Cannon(const RenderWindow &window);
    void update(const RenderWindow &window, float dt);
    void draw(const RenderWindow &window);
    void handleEvent(const std::optional<Event> &event) const;
};

#endif //PHYMATH_SANDBOX_CANNON_H
