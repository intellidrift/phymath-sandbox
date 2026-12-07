#ifndef PHYMATH_SANDBOX_TEXTFIELD_H
#define PHYMATH_SANDBOX_TEXTFIELD_H

#include <SFML/Graphics/Font.hpp>
#include <SFML/Graphics/RectangleShape.hpp>
#include <SFML/Graphics/RenderWindow.hpp>
#include <SFML/Graphics/Text.hpp>

using namespace std;
using namespace sf;


class TextField
{
private:
    Font   m_font;

    Text   m_text;
    RectangleShape m_shape;
    String m_textBuffer;
    bool   m_selected;

public:
    TextField(const Font &font, const String &textFromfield);
    ~TextField() override = default;

    bool isSelected();
};
#endif //PHYMATH_SANDBOX_TEXTFIELD_H