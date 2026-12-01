#ifndef PHYMATH_SANDBOX_WORLD_H
#define PHYMATH_SANDBOX_WORLD_H

#include "../physics/CircleBody.h"
#include <memory>
#include <vector>

class World
{
private:
    vector<unique_ptr<CircleBody>> m_bodies;
    Vector2u                       m_bounds;

public:
    explicit World(const Vector2u &bounds);

    ~World() = default;

    void resolveWindowBounds(CircleBody &ball);

    void handleEvent(const optional<Event> &event);

    void nextState(float dt);

    void render(RenderWindow &window);
};

using namespace std;

#endif //PHYMATH_SANDBOX_WORLD_H
