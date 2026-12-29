#include "../inc/StateMenu.h"

namespace bb
{
   StateMenu::StateMenu(StateStack* stack) : State(stack)
   {
      const sf::Font& font = Context::get()->resources.getFont(FontID::PIXEL);

      m_title.setFont(font);
      m_title.setString("Penguin Blaster");
      m_title.setCharacterSize(44);
      m_title.setFillColor(sf::Color(112, 220, 255));
      m_title.setPosition(240.f - m_title.getLocalBounds().width / 2, 45.f);

      float y = 145.f;
      for (const char* text : {"2 PLAYERS", "3 PLAYERS", "4 PLAYERS", "GUIDE", "QUIT"})
      {
         m_items.emplace_back(sf::Vector2f(240.f, y), text, font);
         y += 60.f;
      }
      m_items[0].select();
   }

   void StateMenu::draw(sf::RenderTarget& target, sf::RenderStates states) const
   {
      target.clear(sf::Color(16, 29, 55));
      target.draw(m_title);
      for (const auto& item : m_items)
      {
         target.draw(item);
      }
   }

   void StateMenu::event(const sf::Event& event)
   {
      if (event.type != sf::Event::KeyReleased)
         return;

      switch (event.key.code)
      {
      case sf::Keyboard::Up:
      case sf::Keyboard::W:
         updateSelected(-1);
         break;
      case sf::Keyboard::Down:
      case sf::Keyboard::S:
         updateSelected(1);
         break;
      case sf::Keyboard::Space:
      case sf::Keyboard::Enter:
         performSelected();
         break;
      default:
         break;
      }
   }

   void StateMenu::update(float)
   {
   }

   void StateMenu::updateSelected(int direction)
   {
      m_items[m_selected].deselect();
      m_selected += direction;
      if (m_selected < 0)
         m_selected = static_cast<int>(m_items.size()) - 1;
      else if (m_selected == m_items.size())
         m_selected = 0;
      m_items[m_selected].select();
   }

   void StateMenu::performSelected()
   {
      if (m_selected < 3)
         pushState(StateID::GAME, m_selected + 2);
      else if (m_selected == 3)
         pushState(StateID::GUIDE);
      else
         Context::get()->window.close();
   }
}
