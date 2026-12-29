#include "../inc/Context.h"
#include "../inc/PlayerSprite.h"

namespace bb
{
   PlayerSprite::PlayerSprite(int id, const sf::Vector2f& position)
   {
      if (id < 0 || id > 3)
      {
         throw std::runtime_error("PlayerSprite::PlayerSprite Wrong player id. Failed to create sprite");
      }

      switch (id)
      {
      case 0:
         m_sprite.setTexture(Context::get()->resources.getTexture(TextureID::PENGUIN0));
         break;
      case 1:
         m_sprite.setTexture(Context::get()->resources.getTexture(TextureID::PENGUIN1));
         break;
      case 2:
         m_sprite.setTexture(Context::get()->resources.getTexture(TextureID::PENGUIN2));
         break;
      case 3:
         m_sprite.setTexture(Context::get()->resources.getTexture(TextureID::PENGUIN3));
         break;
      default:
         throw std::runtime_error("Player::Player Wrong player id. Failed to create player");
         break;
      }

      m_sprite.setPosition(position);
      m_sprite.setTextureRect(sf::IntRect(0, 0, 32, 32));
   }

   void PlayerSprite::draw(sf::RenderTarget& target, sf::RenderStates states) const
   {
      target.draw(m_sprite);
   }

   void PlayerSprite::update(float dt)
   {
      if (m_dead)
      {
         return;
      }

      m_time += dt;

      int current_animation = m_sprite.getTextureRect().top / m_sprite.getTextureRect().height;
      int current_frame = m_sprite.getTextureRect().left / m_sprite.getTextureRect().width;
      if (current_animation <= 3)
      {
         while (m_time >= m_idle_time_per_frame)
         {
            m_time -= m_idle_time_per_frame;
            current_frame = (current_frame + 1) % m_frames;
            if (current_frame == 2)
            {
               int random_number = std::rand() % 100;

               if (random_number <= 85)
               {
                  current_frame = 0;
               }
            }
         }
      }
      else if (current_animation <= 7)
      {
         while (m_time >= m_run_time_per_frame)
         {
            m_time -= m_run_time_per_frame;
            current_frame = (current_frame + 1) % m_frames;
         }
      }
      else
      {
         while (m_time >= m_idle_time_per_frame)
         {
            m_time -= m_idle_time_per_frame;
            current_frame = (current_frame + 1);
            if (current_frame == m_frames)
            {
               m_dead = true;
               return;
            }
         }
      }

      sf::IntRect new_texture_rect = sf::IntRect(
         current_frame * m_sprite.getTextureRect().width,
         current_animation * m_sprite.getTextureRect().height,
         m_sprite.getTextureRect().width, m_sprite.getTextureRect().height);
      m_sprite.setTextureRect(new_texture_rect);
   }

   bool PlayerSprite::isDying() const
   {
      return getAnimation() == PlayerAnimation::DEAD;
   }

   bool PlayerSprite::isDead() const
   {
      return m_dead;
   }

   PlayerAnimation PlayerSprite::getAnimation() const
   {
      return (PlayerAnimation)(m_sprite.getTextureRect().top / m_sprite.getTextureRect().height);
   }

   void PlayerSprite::setAnimation(PlayerAnimation animation)
   {
      int current_animation = m_sprite.getTextureRect().top / m_sprite.getTextureRect().height;
      if ((int)animation == current_animation)
      {
         return;
      }

      sf::IntRect new_texture_rect = sf::IntRect(0,
         (int)animation * m_sprite.getTextureRect().height,
         m_sprite.getTextureRect().width, m_sprite.getTextureRect().height);
      m_sprite.setTextureRect(new_texture_rect);
   }

   sf::Vector2f PlayerSprite::getPosition() const
   {
      return m_sprite.getPosition();
   }

   void PlayerSprite::setPosition(const sf::Vector2f& position)
   {
      m_sprite.setPosition(position);
   }

   float PlayerSprite::getRunTimePerFrame() const
   {
      return m_run_time_per_frame;
   }

   void PlayerSprite::setRunTimePerFrame(float run_time_per_frame)
   {
      if (m_run_time_per_frame > 0.016f)
      {
         m_run_time_per_frame = run_time_per_frame;
      }
   }

}
