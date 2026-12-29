#include "../inc/MenuItem.h"

namespace bb
{
   MenuItem::MenuItem(const sf::Vector2f& position,
      const std::string& text, const sf::Font& font)
   {
      m_text.setPosition(position);
      m_text.setString(text);
      m_text.setFont(font);
      m_text.setCharacterSize(28);
      m_text.setOrigin(m_text.getLocalBounds().width / 2, 0.f);
      deselect();
   }

   void MenuItem::draw(sf::RenderTarget& target, sf::RenderStates states) const
   {
      target.draw(m_text);
   }

   void MenuItem::deselect()
   {
      m_selected = false;
      m_text.setFillColor(sf::Color::White);
   }

   void MenuItem::select()
   {
      m_selected = true;
      m_text.setFillColor(sf::Color(255, 215, 83));
   }

   bool MenuItem::isSelected() const
   {
      return m_selected;
   }

   std::string MenuItem::getText() const
   {
      return m_text.getString();
   }
}
