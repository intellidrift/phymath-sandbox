#ifndef PHYMATH_SANDBOX_CIRCLEBODY_H
#define PHYMATH_SANDBOX_CIRCLEBODY_H

#include "LineBody.h"
#include <SFML/Graphics.hpp>
#include <SFML/Graphics/CircleShape.hpp>
#include <SFML/Window/Event.hpp>

using namespace sf;
using namespace std;

class CircleBody : public CircleShape
{
public:
    CircleBody(
        const Vector2f &position, const Vector2f &velocity, float radius = 30, float mass = 10);
    ~CircleBody() override = default;

    void handleEvent(const RenderWindow &window, const optional<Event> &event) const;
    void update(float dt);

    Vector2f getVelocity() const;
    void     setVelocity(const Vector2f &value);
    Vector2f getAcceleration() const;
    void     setAcceleration(const Vector2f &value);
    float    getMass() const;
    void     setMass(float value);
    float    getInvM() const;
    void     setInvM(float value);
    bool     contains(const Vector2f &point) const;

    void draw(RenderWindow &window) const;

private:
    LineBody m_line;
    Vector2f m_velocity;
    Vector2f m_acceleration;
    float    m_mass;
    float    m_invM;
    Vector2f m_gravity;
    float    m_angle;
    float    m_angularVelocity;
};

#endif //PHYMATH_SANDBOX_CIRCLEBODY_H
