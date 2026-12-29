#pragma once

#include "SFML/Graphics.hpp"
#include <memory>

namespace bb
{
   class Collisionable
   {
   public:
      Collisionable();

      bool checkCollision(const std::shared_ptr<Collisionable>& other) const;
      bool checkCollision(const sf::FloatRect& rect);

      virtual sf::FloatRect getCollisionRect() const = 0;
   };
}
