#include "../inc/Block.h"
#include "../inc/Context.h"

namespace bb
{
   Block::Block(BlockType type, const sf::Vector2f& position) : m_type(type)
   {
      m_sprite.setTexture(Context::get()->resources.getTexture(TextureID::BLOCKS));
      m_sprite.setPosition(position);
      int rand_x = (std::rand() % 9) * 32;
      int y = (int)type * 32;
      m_sprite.setTextureRect(sf::IntRect(rand_x, y, 32, 32));
   }

   void Block::draw(sf::RenderTarget& target, sf::RenderStates states) const
   {
      target.draw(m_sprite);
   }

   sf::FloatRect Block::getCollisionRect() const
   {
      return sf::FloatRect(m_sprite.getPosition().x,
         m_sprite.getPosition().y, (float)m_sprite.getTextureRect().width,
         (float)m_sprite.getTextureRect().height);
   }

   BlockType Block::getType() const
   {
      return m_type;
   }

   sf::Vector2f Block::getPosition() const
   {
      return m_sprite.getPosition();
   }
}
