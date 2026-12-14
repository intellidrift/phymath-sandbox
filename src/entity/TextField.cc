#include "TextField.h"

#include <SFML/Graphics/RenderTarget.hpp>
#include <SFML/Graphics/RenderWindow.hpp>
#include <SFML/Window/Clipboard.hpp>
#include <iostream>

TextField::TextField(const Font &font)
    : m_font(font)
    , m_text(m_font)
    , m_rect({500, 500})
    , m_textBuffer("type...")
    , m_selected(false)
{
    m_rect.setSize({340, 50});
    m_rect.setFillColor(Color::White);
    m_rect.setPosition({200, 300});

    m_text.setFillColor(Color::Black);
    m_text.setCharacterSize(24);
    m_text.setPosition({200, 310});
    m_text.setString(m_textBuffer);
}

void TextField::handleEvent(const optional<Event> &event)
{
    if (const auto *textEntered = event->getIf<Event::TextEntered>()) {
        if (textEntered->unicode >= 32) {
            m_textBuffer.push_back(textEntered->unicode);
            m_text.setString(m_textBuffer);
        }
    }
    if (const auto *keyPressed = event->getIf<Event::KeyPressed>()) {
        if (keyPressed->code == Keyboard::Key::Backspace) {
            if (!m_textBuffer.empty()) {
                m_textBuffer.pop_back();
                m_text.setString(m_textBuffer);
            }
        }
    }
}

void TextField::update(float dt) const
{
    // m_text.setString(m_textBuffer);
}

void TextField::draw(RenderWindow &window) const
{
    window.draw(m_rect);
    window.draw(m_text);
}

bool TextField::isSelected() const
{
    return m_selected;
}