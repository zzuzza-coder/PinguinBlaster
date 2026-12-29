#include "../inc/StateGuide.h"

namespace bb
{
   StateGuide::StateGuide(StateStack* stack)
      : State(stack)
   {
      m_text.setFont(Context::get()->resources.getFont(FontID::PIXEL));
      m_text.setPosition(16.f, 50.f);
      m_text.setString("PLAYER 0 : WASD + SPACE\n\nPLAYER 1 : ARROWS + ENTER\n\nPLAYER 2 : IJKL + P\n\nPLAYER 3 : 8546 + 0\n\nESCAPE : BACK TO MENU");
   }

   void StateGuide::draw(sf::RenderTarget& target, sf::RenderStates states) const
   {
      target.draw(m_text);
   }

   void StateGuide::event(const sf::Event& event)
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

   void StateGuide::update(float dt)
   {
   }

   void StateGuide::backToMenu()
   {
      popState();
   }
}
