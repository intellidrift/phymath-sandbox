#include "TextField.h"

#include <SFML/Graphics/RenderTarget.hpp>
#include <SFML/Graphics/RenderWindow.hpp>

TextField::TextField(const Font &font, const String &textFromfield)
    : m_text(font)
    , m_textBuffer(textFromfield)
    , m_selected(false)
{
    setSize({300, 50});
    setFillColor(Color::White);
    setPosition({200, 300});

    m_text.setFillColor(Color::Black);
    m_text.setCharacterSize(24);
    m_text.setPosition({2010, 2010});
    m_text.setString(m_textBuffer);

}

bool TextField::isSelected()
{
    return m_selected;
}