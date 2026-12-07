#ifndef PHYMATH_SANDBOX_CIRCLEBODY_H
#define PHYMATH_SANDBOX_CIRCLEBODY_H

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
    CircleBody(const CircleBody &other);
    CircleBody(CircleBody &&other) = delete;
    CircleBody  &operator=(const CircleBody &other);
    CircleBody &&operator=(CircleBody &&other) = delete;
    ~CircleBody() override                     = default;

    void handleEvent(const optional<Event> &event) const;
    void update(float dt);

    CircleShape getShape() const;
    void        setShape(const CircleShape &value);
    Vector2f    getVelocity() const;
    void        setVelocity(const Vector2f &value);
    Vector2f    getAcceleration() const;
    void        setAcceleration(const Vector2f &value);
    float       getMass() const;
    void        setMass(float value);
    float       getInvM() const;
    void        setInvM(float value);

    void draw(const RenderWindow &window) const;

private:
    CircleShape m_shape;
    Vector2f    m_velocity;
    Vector2f    m_acceleration;
    float       m_mass;
    float       m_invM;
};

#endif //PHYMATH_SANDBOX_CIRCLEBODY_H
