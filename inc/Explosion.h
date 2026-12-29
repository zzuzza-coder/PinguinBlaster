#pragma once

#include "Bomb.h"
#include "Collisionable.h"

namespace bb
{
   class Explosion final : public Collisionable, public sf::Drawable, public Updatable
   {
   public:
      Explosion(BombType type, const sf::Vector2f& position);

      void draw(sf::RenderTarget& target, sf::RenderStates states) const override;
      void update(float dt) override;

      sf::FloatRect getCollisionRect() const override;

      bool hasEnded() const;

   private:
      AnimatedSprite m_sprite;
      sf::FloatRect m_collision_rect;
   };
}
