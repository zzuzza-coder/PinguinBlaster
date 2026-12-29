#pragma once

#include <SFML/Graphics.hpp>

#include "AnimatedSprite.h"
#include "Collisionable.h"

namespace bb
{
   enum class UpgradeType
   {
      ADDITIONAL_BOMB = 0,
      BOMB_TYPE,
      SPEED
   };

   class Upgrade : public Collisionable, public sf::Drawable, public Updatable
   {
   public:
      Upgrade(UpgradeType type, const sf::Vector2f& position);

      void draw(sf::RenderTarget& target, sf::RenderStates states) const override;
      void update(float dt) override;
      sf::FloatRect getCollisionRect() const override;

      UpgradeType getType() const;
      bool isDestructible() const;

   private:
      AnimatedSprite m_sprite;
      sf::FloatRect m_collision_rect;
      UpgradeType m_type;
      bool m_destructible = false;
      float m_time = 0.f;
   };
}
