#ifndef PHYMATH_SANDBOX_TEXTBODY_H
#define PHYMATH_SANDBOX_TEXTBODY_H
#include <SFML/Graphics/Font.hpp>
#include <SFML/Graphics/RectangleShape.hpp>
#include <SFML/Graphics/RenderWindow.hpp>

using namespace sf;

class LineBody : public RectangleShape
{
    float m_thickness;

public:
    LineBody(const Vector2f &from, const Vector2f &to, float thickness);
    void update(const Vector2f &from, const Vector2f &to);
    void draw(RenderWindow &window) const;
    void handleEvent() const;
};

#endif //PHYMATH_SANDBOX_TEXTBODY_H
