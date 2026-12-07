#ifndef PHYMATH_SANDBOX_WORLD_H
#define PHYMATH_SANDBOX_WORLD_H

#include "../physics/CircleBody.h"
#include "../physics/TextField.h"
#include <memory>
#include <vector>

class World
{
    vector<unique_ptr<CircleShape>> m_shapes;
    vector<unique_ptr<Text>>        m_texts;
    vector<unique_ptr<CircleBody>>  m_bodies;
    Vector2u                        m_bounds;
    Font                            m_font;
    Text                            m_text;
    TextField                       m_textField;
    View                            m_view;

public:
    explicit World(const Vector2u &bounds);
    ~World() = default;

    void resolveWindowBounds(CircleBody &body) const;
    void resolveCollision(CircleBody &a, CircleBody &b) const;
    void handleEvent(const RenderWindow &window, const optional<Event> &event);
    void update(float dt);
    void render(RenderWindow &window, float dt);
};

#endif //PHYMATH_SANDBOX_WORLD_H
