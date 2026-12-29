#include "../inc/Context.h"
#include "../inc/Upgrade.h"

namespace bb
{
   Upgrade::Upgrade(UpgradeType type, const sf::Vector2f& position)
      : m_sprite(Context::get()->resources.getTexture(TextureID::UPGRADES),
         sf::IntRect(0, (int)type * 32, 32, 32), 0.2f, 2, true),
      m_collision_rect(sf::FloatRect(13, 13, 10, 10)), m_type(type)
   {
      m_sprite.setPosition(position);
   }

   void Upgrade::draw(sf::RenderTarget& target, sf::RenderStates states) const
   {
      target.draw(m_sprite);
   }

   void Upgrade::update(float dt)
   {
      m_time += dt;
      if (m_time > 2.f)
      {
         m_time = 0.f;
         m_destructible = true;
      }

      m_sprite.update(dt);
   }

   sf::FloatRect Upgrade::getCollisionRect() const
   {
      sf::FloatRect real_collision_rect = m_collision_rect;
      real_collision_rect.left += m_sprite.getPosition().x;
      real_collision_rect.top += m_sprite.getPosition().y;
      return real_collision_rect;
   }

   UpgradeType Upgrade::getType() const
   {
      return m_type;
   }

   bool Upgrade::isDestructible() const
   {
      return m_destructible;
   }
}
