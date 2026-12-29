#pragma once

#include "Collisionable.h"

namespace bb
{
   enum class BlockType
   {
      Snowy = 0,
      Icy,
      Woody
   };

   class Block : public sf::Drawable, public Collisionable
   {
   public:
      Block(BlockType type, const sf::Vector2f& position);

      void draw(sf::RenderTarget& target, sf::RenderStates states) const override;

      sf::FloatRect getCollisionRect() const override;

      BlockType getType() const;
      sf::Vector2f getPosition() const;

   private:
      sf::Sprite m_sprite;
      BlockType m_type;
   };
}
