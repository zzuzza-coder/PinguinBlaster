#include "../inc/Context.h"
#include "../inc/Explosion.h"

namespace bb
{
   Explosion::Explosion(BombType type, const sf::Vector2f& position)
      : m_sprite(Context::get()->resources.getTexture(TextureID::EXPLOSIONS),
         sf::IntRect(0, (int)type * 64, 64, 64), 0.08f, 9, false)
   {
      m_sprite.setPosition(position);
      switch (type)
      {
      case BombType::Normal:
         m_collision_rect = sf::FloatRect(17, 19, 29, 29);
         break;
      case BombType::Skull:
         m_collision_rect = sf::FloatRect(13, 16, 38, 38);
         break;
      case BombType::Dynamite:
         m_collision_rect = sf::FloatRect(8, 11, 48, 48);
         break;
      case BombType::Holy:
         m_collision_rect = sf::FloatRect(5, 10, 58, 54);
         break;
      default:
         throw std::runtime_error("Explosion::Explosion Failed to create explosion, wrong bomb type");
         break;
      }
   }

   void Explosion::draw(sf::RenderTarget& target, sf::RenderStates states) const
   {
      target.draw(m_sprite);
   }

   void Explosion::update(float dt)
   {
      m_sprite.update(dt);
   }

   sf::FloatRect Explosion::getCollisionRect() const
   {
      sf::FloatRect real_collision_rect = m_collision_rect;
      real_collision_rect.left += m_sprite.getPosition().x;
      real_collision_rect.top += m_sprite.getPosition().y;
      return real_collision_rect;
   }

   bool Explosion::hasEnded() const
   {
      return m_sprite.hasEnded();
   }
}
