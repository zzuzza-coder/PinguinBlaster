#include "../inc/Context.h"
#include "../inc/Player.h"
#include "../inc/StateGame.h"

#include <algorithm>

namespace bb
{
   Player::Player(int id, const sf::Vector2f& position, StateGame& game)
      : m_id(id), m_collision_rect(sf::FloatRect(12, 2, 9, 28)),
      m_collision_rect_blocks(sf::FloatRect(12, 24, 9, 6)),
      m_sprite(id, position), m_game(game)
   {
      if (id == 0)
      {
         m_keys[0] = sf::Keyboard::S;
         m_keys[1] = sf::Keyboard::D;
         m_keys[2] = sf::Keyboard::W;
         m_keys[3] = sf::Keyboard::A;
         m_keys[4] = sf::Keyboard::Space;
      }
      else if (id == 1)
      {
         m_keys[0] = sf::Keyboard::Down;
         m_keys[1] = sf::Keyboard::Right;
         m_keys[2] = sf::Keyboard::Up;
         m_keys[3] = sf::Keyboard::Left;
         m_keys[4] = sf::Keyboard::Enter;
      }
      else if (id == 2)
      {
         m_keys[0] = sf::Keyboard::K;
         m_keys[1] = sf::Keyboard::L;
         m_keys[2] = sf::Keyboard::I;
         m_keys[3] = sf::Keyboard::J;
         m_keys[4] = sf::Keyboard::P;
      }
      else if (id == 3)
      {
         m_keys[0] = sf::Keyboard::Numpad5;
         m_keys[1] = sf::Keyboard::Numpad6;
         m_keys[2] = sf::Keyboard::Numpad8;
         m_keys[3] = sf::Keyboard::Numpad4;
         m_keys[4] = sf::Keyboard::Numpad0;
      }
   }

   void Player::draw(sf::RenderTarget& target, sf::RenderStates states) const
   {
      target.draw(m_sprite);
   }

   void Player::event(const sf::Event& event)
   {
      if (m_sprite.isDying())
      {
         return;
      }

      if (event.type == sf::Event::KeyPressed)
      {
         if (event.key.code == m_keys[0])
         {
            m_sprite.setAnimation(PlayerAnimation::RUN_DOWN);
            m_direction.y = 1.f;
            if (m_direction.x != 0.f)
            {
               m_direction.x /= 1.41f;
               m_direction.y /= 1.41f;
            }
         }
         else if (event.key.code == m_keys[1])
         {
            m_sprite.setAnimation(PlayerAnimation::RUN_RIGHT);
            m_direction.x = 1.f;
            if (m_direction.y != 0.f)
            {
               m_direction.x /= 1.41f;
               m_direction.y /= 1.41f;
            }
         }
         else if (event.key.code == m_keys[2])
         {
            m_sprite.setAnimation(PlayerAnimation::RUN_UP);
            m_direction.y = -1.f;
            if (m_direction.x != 0.f)
            {
               m_direction.x /= 1.41f;
               m_direction.y /= 1.41f;
            }
         }
         else if (event.key.code == m_keys[3])
         {
            m_sprite.setAnimation(PlayerAnimation::RUN_LEFT);
            m_direction.x = -1.f;
            if (m_direction.y != 0.f)
            {
               m_direction.x /= 1.41f;
               m_direction.y /= 1.41f;
            }
         }
      }

      if (event.type == sf::Event::KeyReleased)
      {
         if (event.key.code == m_keys[0])
         {
            if (m_direction.x < 0)
            {
               m_direction.x = -1.f;
               m_sprite.setAnimation(PlayerAnimation::RUN_LEFT);
            }
            else if (m_direction.x > 0.f)
            {
               m_direction.x = 1.f;
               m_sprite.setAnimation(PlayerAnimation::RUN_RIGHT);
            }
            else
            {
               if (m_direction.y > 0)
               {
                  m_sprite.setAnimation(PlayerAnimation::IDLE_DOWN);
               }
               else
               {
                  m_sprite.setAnimation(PlayerAnimation::RUN_UP);
               }
            }
            if (m_direction.y > 0.f)
            {
               m_direction.y = 0.f;
            }
         }
         else if (event.key.code == m_keys[1])
         {
            if (m_direction.y < 0)
            {
               m_direction.y = -1.f;
               m_sprite.setAnimation(PlayerAnimation::RUN_UP);
            }
            else if (m_direction.y > 0.f)
            {
               m_direction.y = 1.f;
               m_sprite.setAnimation(PlayerAnimation::RUN_DOWN);
            }
            else
            {
               if (m_direction.x > 0)
               {
                  m_sprite.setAnimation(PlayerAnimation::IDLE_RIGHT);
               }
               else
               {
                  m_sprite.setAnimation(PlayerAnimation::RUN_LEFT);
               }
            }
            if (m_direction.x > 0.f)
            {
               m_direction.x = 0.f;
            }
         }
         else if (event.key.code == m_keys[2])
         {
            if (m_direction.x < 0)
            {
               m_direction.x = -1.f;
               m_sprite.setAnimation(PlayerAnimation::RUN_LEFT);
            }
            else if (m_direction.x > 0.f)
            {
               m_direction.x = 1.f;
               m_sprite.setAnimation(PlayerAnimation::RUN_RIGHT);
            }
            else
            {
               if (m_direction.y < 0)
               {
                  m_sprite.setAnimation(PlayerAnimation::IDLE_DOWN);
               }
               else
               {
                  m_sprite.setAnimation(PlayerAnimation::RUN_UP);
               }
            }
            if (m_direction.y < 0.f)
            {
               m_direction.y = 0.f;
            }
         }
         else if (event.key.code == m_keys[3])
         {
            if (m_direction.y < 0)
            {
               m_direction.y = -1.f;
               m_sprite.setAnimation(PlayerAnimation::RUN_UP);
            }
            else if (m_direction.y > 0.f)
            {
               m_direction.y = 1.f;
               m_sprite.setAnimation(PlayerAnimation::RUN_DOWN);
            }
            else
            {
               if (m_direction.x < 0)
               {
                  m_sprite.setAnimation(PlayerAnimation::IDLE_LEFT);
               }
               else
               {
                  m_sprite.setAnimation(PlayerAnimation::RUN_RIGHT);
               }
            }
            if (m_direction.x < 0.f)
            {
               m_direction.x = 0.f;
            }
         }

         if (event.key.code == m_keys[4])
         {
            m_game.addBomb(m_bomb_type, getPosition().x, getPosition().y, m_id);
         }
      }
   }

   void Player::update(float dt)
   {
      m_sprite.update(dt);
      if (isDying() || isDead())
      {
         return;
      }
      randomSound();

      sf::Vector2f new_position = getPosition();
      new_position.x += m_direction.x * m_speed;
      new_position.y += m_direction.y * m_speed;

      sf::FloatRect collision_rect = getCollisionRectBlocks();
      collision_rect.left += m_direction.x * m_speed;
      collision_rect.top += m_direction.y * m_speed;

      for (auto upgrade_it = m_game.m_upgrades.begin(); upgrade_it != m_game.m_upgrades.end();)
      {
         if (checkCollision(*upgrade_it))
         {
            m_game.playSound(SoundID::UPGRADE);
            switch (upgrade_it->get()->getType())
            {
            case UpgradeType::ADDITIONAL_BOMB:
               ++m_bombs;
               break;
            case UpgradeType::BOMB_TYPE:
               m_bomb_type = (BombType)std::min((int)m_bomb_type + 1, 3);
               break;
            case UpgradeType::SPEED:
               m_speed += 0.1f;
               m_sprite.setRunTimePerFrame(m_sprite.getRunTimePerFrame() - 0.01f);
               break;
            }
            upgrade_it = m_game.m_upgrades.erase(upgrade_it);
         }
         else
         {
            ++upgrade_it;
         }
      }

      if (collision_rect.left < 0.f || collision_rect.left > 480.f - collision_rect.width ||
         collision_rect.top < 0.f || collision_rect.top > 480.f - collision_rect.height)
      {
         return;
      }

      for (const auto& block : m_game.m_blocks)
      {
         if (block->getType() == BlockType::Snowy)
         {
            continue;
         }

         if (block->checkCollision(collision_rect))
         {
            return;
         }
      }

      setPosition(new_position);
   }

   sf::FloatRect Player::getCollisionRect() const
   {
      sf::FloatRect real_collision_rect = m_collision_rect;
      real_collision_rect.left += getPosition().x;
      real_collision_rect.top += getPosition().y;
      return real_collision_rect;
   }

   sf::FloatRect Player::getCollisionRectBlocks() const
   {
      sf::FloatRect real_collision_rect_blocks = m_collision_rect_blocks;
      real_collision_rect_blocks.left += getPosition().x;
      real_collision_rect_blocks.top += getPosition().y;
      return real_collision_rect_blocks;
   }

   int Player::getBombs() const
   {
      return m_bombs;
   }

   void Player::setBombs(int bombs)
   {
      m_bombs = bombs;
   }

   sf::Vector2f Player::getPosition() const
   {
      return m_sprite.getPosition();
   }

   void Player::setPosition(const sf::Vector2f& position)
   {
      m_sprite.setPosition(position);
   }

   bool Player::isDead() const
   {
      return m_sprite.isDead();
   }

   bool Player::isDying() const
   {
      return m_sprite.isDying();
   }

   void Player::setDying(bool dead)
   {
      if (dead == true)
      {
         m_sprite.setAnimation(PlayerAnimation::DEAD);
         m_direction = sf::Vector2f(0.f, 0.f);
      }
   }

   void Player::randomSound()
   {
      int random_number = std::rand() % 1000;
      if (random_number < 1)
      {
         random_number = std::rand() % 3;
         m_game.playSound((SoundID)((int)SoundID::CALL0 + random_number));
      }
   }
}
