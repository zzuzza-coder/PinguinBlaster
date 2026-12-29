#pragma once

#include <SFML/Graphics.hpp>

namespace bb
{
   class Eventable
   {
   public:

      virtual void event(const sf::Event& event) = 0;
   };
}
