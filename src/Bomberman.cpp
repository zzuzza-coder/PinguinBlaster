#include "../inc/Bomberman.h"

namespace bb
{
   Bomberman::Bomberman() : m_state_stack(StateID::MENU)
   {
   }

   void Bomberman::run()
   {
      sf::Clock clock;
      sf::Time time = sf::Time::Zero;
      while (Context::get()->window.isOpen())
      {
         events();
         time += clock.restart();
         while (time >= Context::get()->time_per_frame)
         {
            time -= Context::get()->time_per_frame;
            update();
         }
         draw();
      }
   }

   void Bomberman::draw()
   {
      Context::get()->window.clear();
      Context::get()->window.draw(m_state_stack);
      Context::get()->window.display();
   }

   void Bomberman::events()
   {
      sf::Event event;
      while (Context::get()->window.pollEvent(event))
      {
         if (event.type == sf::Event::Closed)
         {
            Context::get()->window.close();
         }

         m_state_stack.event(event);
      }
   }

   void Bomberman::update()
   {
      m_state_stack.update(Context::get()->time_per_frame.asSeconds());
   }
}
