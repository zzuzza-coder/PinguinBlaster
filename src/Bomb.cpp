#include "../inc/Bomb.h"
#include "../inc/Context.h"

namespace bb
{
   Bomb::Bomb(BombType type, const sf::Vector2f& position, int player_id)
      : m_type(type), m_sprite(Context::get()->resources.getTexture(TextureID::BOMBS),
         sf::IntRect(0, (int)type * 32, 32, 32), 0.16f, 9, false), m_player_id(player_id)
   {
      m_sprite.setPosition(position);
   }

   void Bomb::draw(sf::RenderTarget& target, sf::RenderStates states) const
   {
      target.draw(m_sprite);
   }

   void Bomb::update(float dt)
   {
      m_sprite.update(dt);
   }

   bool Bomb::hasExploded() const
   {
      return m_sprite.hasEnded();
   }

   BombType Bomb::getType() const
   {
      return m_type;
   }

   sf::Vector2f Bomb::getPosition() const
   {
      return m_sprite.getPosition();
   }

   int Bomb::getPlayerId() const
   {
      return m_player_id;
   }
}
