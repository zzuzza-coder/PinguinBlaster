#include "../inc/Collisionable.h"

namespace bb
{
   Collisionable::Collisionable()
   {
   }

   bool Collisionable::checkCollision(const std::shared_ptr<Collisionable>& other) const
   {
      return getCollisionRect().intersects(other->getCollisionRect());
   }

   bool Collisionable::checkCollision(const sf::FloatRect& rect)
   {
      return getCollisionRect().intersects(rect);
   }
}
