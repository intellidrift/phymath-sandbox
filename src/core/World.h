#ifndef PHYMATH_SANDBOX_WORLD_H
#define PHYMATH_SANDBOX_WORLD_H

#include "../entity/CircleBody.h"
#include "../entity/TextField.h"
#include <memory>
#include <vector>

class World
{
    vector<unique_ptr<Text>>       m_texts;
    VertexArray                    m_lines;
    vector<unique_ptr<CircleBody>> m_bodies;

    Vector2u  m_bounds;
    Font      m_font;
    TextField m_textField;
    View      m_view;

    RectangleShape m_cannon;

public:
    explicit World(const Vector2u &bounds);
    ~World() = default;

    // TODO: Нужен свой класс для обработки сиего флака.
    // void detectCollision();
    void resolveWindowBounds(CircleBody &body) const;
    void resolveCollision(CircleBody &a, CircleBody &b) const;

    void handleEvent(const RenderWindow &window, const optional<Event> &event);
    void update(float dt) const;
    void render(RenderWindow &window, float dt);
    // Clocks
    // Mouse
    // Lines
};

#endif //PHYMATH_SANDBOX_WORLD_H
