#include "../inc/StateEnd.h"

namespace bb
{
   StateEnd::StateEnd(StateStack* stack, int win_player_id)
      : State(stack)
   {
      m_text.setFont(Context::get()->resources.getFont(FontID::PIXEL));
      m_text.setPosition(16.f, 50.f);
      m_text.setString("THE GAME HAS ENDED.\n\nPLAYER " + std::to_string(win_player_id) + " WON!\n\nESCAPE : BACK TO MENU");

      if (win_player_id == 0)
      {
         m_text.setFillColor(sf::Color::Yellow);
      }
      else if (win_player_id == 1)
      {
         m_text.setFillColor(sf::Color::Blue);
      }
      else if (win_player_id == 2)
      {
         m_text.setFillColor(sf::Color::Green);
      }
      else
      {
         m_text.setFillColor(sf::Color::Red);
      }
   }

   void StateEnd::draw(sf::RenderTarget& target, sf::RenderStates states) const
   {
      target.draw(m_text);
   }

   void StateEnd::event(const sf::Event& event)
   {
      if (event.type == sf::Event::KeyReleased)
      {
         switch (event.key.code)
         {
         case sf::Keyboard::Escape:
            backToMenu();
            break;
         }
      }
   }

   void StateEnd::update(float dt)
   {
   }

   void StateEnd::backToMenu()
   {
      popState();
   }
}
