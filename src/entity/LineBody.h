#ifndef PHYMATH_SANDBOX_TEXTBODY_H
#define PHYMATH_SANDBOX_TEXTBODY_H
#include "Body.h"
#include <SFML/Graphics/Font.hpp>
#include <SFML/Graphics/Text.hpp>

using namespace sf;

class TextBody : public Text, public Body
{

public:
    TextBody(Font font);
    void update() override;
    void draw() override;
    void handleEvent() override;
};

#endif //PHYMATH_SANDBOX_TEXTBODY_H
