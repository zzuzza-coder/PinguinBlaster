#include "../inc/AnimatedSprite.h"

namespace bb
{
   AnimatedSprite::AnimatedSprite(const sf::Texture& texture,
      const sf::IntRect& frame, float time_per_frame,
      int frames, bool infinite)
      : m_time_per_frame(time_per_frame), m_frames(frames), m_infinite(infinite)
   {
      m_sprite.setTexture(texture);
      m_sprite.setTextureRect(frame);
   }

   void AnimatedSprite::draw(sf::RenderTarget& target, sf::RenderStates states) const
   {
      target.draw(m_sprite);
   }

   void AnimatedSprite::update(float dt)
   {
      sf::IntRect frame = m_sprite.getTextureRect();
      m_time += dt;
      while (m_time >= m_time_per_frame)
      {
         m_time -= m_time_per_frame;
         frame.left = frame.left + frame.width;
         if (frame.left == frame.width * m_frames)
         {
            if (m_infinite)
            {
               frame.left = 0;
            }
            else
            {
               m_ended = true;
               return;
            }
         }
         m_sprite.setTextureRect(frame);
      }
   }

   bool AnimatedSprite::hasEnded() const
   {
      return m_ended;
   }

   void AnimatedSprite::setPosition(const sf::Vector2f& position)
   {
      m_sprite.setPosition(position);
   }

   sf::Vector2f AnimatedSprite::getPosition() const
   {
      return m_sprite.getPosition();
   }

   int AnimatedSprite::getFrame() const
   {
      return m_sprite.getTextureRect().left / m_sprite.getTextureRect().width;
   }
}
