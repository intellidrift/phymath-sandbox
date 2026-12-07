#ifndef PHYMATH_SANDBOX_WORLD_H
#define PHYMATH_SANDBOX_WORLD_H

#include "../physics/CircleBody.h"
#include "../ui/TextField.h"
#include <memory>
#include <vector>

class World
{
private:
    vector<unique_ptr<CircleBody>> m_bodies;
    vector<unique_ptr<Text>>       m_texts;
    Vector2u                       m_bounds;
    Font                           m_font;
    Text                           m_text;

    TextField m_textField;

public:
    explicit World(const Vector2u &bounds);
    ~World() = default;
    void resolveWindowBounds(CircleBody &body);
    void handleEvent(const RenderWindow &window, const optional<Event> &event);
    void update(float dt);
    void render(RenderWindow &window, float dt);
};

#endif //PHYMATH_SANDBOX_WORLD_H
