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
    Font           m_font;
    Text           m_text;
    RectangleShape m_rect;
    string         m_textBuffer;
    bool           m_selected;

public:
    explicit TextField(const Font &font);
    ~TextField() = default;

    void handleEvent(const optional<Event> &event);
    void update(float dt) const;
    void draw(RenderWindow &window) const;
    bool isSelected() const;
};
#endif //PHYMATH_SANDBOX_TEXTFIELD_H